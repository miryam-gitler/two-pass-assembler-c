#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "second_pass.h"
#include "utils.h"

void second_pass(CompilationContext *context, char *fileNameile) {
    BOOL hasError = FALSE;
    FILE* extFile = open_file(fileNameile, ".ext");
    if (extFile == NULL) return;
    if (!resolveLabels(context, extFile)) hasError = TRUE;
    if (!validateEntries(context)) hasError = TRUE;
    fclose(extFile);
    cleanupOrGenerateFiles(context, hasError, fileNameile);
}

BOOL resolveLabels(CompilationContext *context, FILE *extFile) {
    int totalInstructionWords = context->IC - MEMORY_FIRST_ADDRESS , line;
    BOOL status = TRUE;
    for (line = 0; line < totalInstructionWords; line++) 
        if (context->uncoding[line] != NULL)
            if (!processSingleLabel(context, line, extFile))
                status = FALSE;    
    return status;
}

BOOL processSingleLabel(CompilationContext *context, int line, FILE *extFile) {
    char* uncodingStr = context->uncoding[line];
    BOOL isRelative = (uncodingStr[0] == '%');
    char* labelName = isRelative ? (uncodingStr + 1) : uncodingStr;
    Label* labelPtr = findLabel(context->labels, context->labelsCount, labelName);
    
    if (labelPtr == NULL) {
        addError(context, "Label not found.", line);
        return FALSE;
    }
    if (isRelative && (labelPtr->attributes & EXTERNAL_ATTRIBUTE)) {
        addError(context, "Relative addressing (%%) cannot be used with external label.", line);
        return FALSE;
    }
    applyLabelToInstruction(labelPtr, line, context->instructionWords, isRelative, extFile);
    return TRUE;
}

void applyLabelToInstruction(Label* labelPtr, int line, short* instruction, BOOL isRelative, FILE* extFile) {
    /* Resolve absolute or relative label address */
    short relative_val = labelPtr->value - (short)(line);
    instruction[line] = (isRelative ? relative_val : labelPtr->value) & DATA_MASK;
    
    /* Set proper A/R/E bits mappings */
    if (labelPtr->attributes & EXTERNAL_ATTRIBUTE) {
        instruction[line] |= (1 << ARE_SHIFT_E);
        fprintf(extFile, "%s\t%04d\n", labelPtr->name, line);
    } 
    else if (isRelative)
        instruction[line] |= (1 << ARE_SHIFT_A);
    else
        instruction[line] |= (1 << ARE_SHIFT_R);
}

BOOL validateEntries(CompilationContext *context) {
    int i;
    BOOL status = TRUE;
    for (i = 0; i < context->labelsCount; i++)
        if (!validate_label_attributes(context, &context->labels[i])) status = FALSE;
    return status;
}

void cleanupOrGenerateFiles(CompilationContext *context, BOOL hasError, char* fileNameile) {
    if (hasError) {
        char* fullPath = (char*)malloc(strlen(fileNameile) + FILE_EXT_LEN);
        if (fullPath == NULL) {
            printf("Memory allocation failed for file path.\n");
            return;
        }
        sprintf(fullPath, "%s.ext", fileNameile);
        remove(fullPath);
        free(fullPath);
    } 
    else {
        generateEntryFile(context, fileNameile);
        generateObjectFile(context, fileNameile);
    }
}

void generateEntryFile(CompilationContext *context, char* fileNameile) {
    int i;
    FILE* entFile = open_file(fileNameile, ".ent");
    if (entFile != NULL) {
        for (i = 0; i < context->labelsCount; i++)
            if (context->labels[i].attributes & ENTRY_ATTRIBUTE)
                fprintf(entFile, "%s\t%04d\n", context->labels[i].name, context->labels[i].value);
        fclose(entFile);
    }
}

void generateObjectFile(CompilationContext *context, char* fileNameile) {
    int i;
    FILE* obFile = open_file(fileNameile, ".ob");
    int currentAddr = MEMORY_FIRST_ADDRESS;
    int instCount = context->IC - MEMORY_FIRST_ADDRESS;
    if (obFile == NULL) return;
    fprintf(obFile, "\t%d %d\n", instCount, context->DC);
    
    /* Loop iteration committing structured machine encodings */
    for (i = 0; i < instCount; i++) {
        char typeChar = getARETypeChar(context->instructionWords[i]);
        fprintf(obFile, "%04d\t%03X\t%c\n", currentAddr++, context->instructionWords[i] & DATA_MASK, typeChar);
    }
    for (i = 0; i < context->DC; i++)
        fprintf(obFile, "%04d\t%03X\tA\n", currentAddr++, context->data[i] & DATA_MASK);
    fclose(obFile);
}

char getARETypeChar(short inst) {
    if (inst & (1 << ARE_SHIFT_A)) return 'A';
    if (inst & (1 << ARE_SHIFT_R)) return 'R';
    if (inst & (1 << ARE_SHIFT_E)) return 'E';
    return '?';
}

int validate_label_attributes(CompilationContext *context, Label* label) {
    if (label->attributes & ENTRY_ATTRIBUTE) {
        if ((label->attributes & CODE_ATTRIBUTE) || (label->attributes & DATA_ATTRIBUTE))
            return TRUE;
        addError(context, "Label declared as .entry but not defined in this file.", label->value);
        return FALSE; 
    }
    return TRUE;
}

