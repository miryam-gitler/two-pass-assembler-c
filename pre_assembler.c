#include "pre_assembler.h"
#include "globals.h"
#include "utils.h"

int process_macros(char* fileName, FILE* fileOutput, CompilationContext *context) {
    Macro macroTable[MAX_MACROS];
    int macroCount = 0, is_mcro_def = FALSE, numberLine = INITIAL_LINE_NUMBER, result ,i;
    char line[LINE_MAX_LENGTH+EXTRA_SPACE];
    FILE* fileInput = fopen(fileName, "r");
    memset(macroTable, 0, sizeof(macroTable));
    if (fileInput == NULL) return FAILED_TO_PARSE;   
    while (fgets(line, LINE_MAX_LENGTH+EXTRA_SPACE, fileInput)) {
        if (!validateLineLength(line, fileInput, numberLine)) return FAILED_TO_PARSE;
        if ((result = processSingleLine(context, line, macroTable, &macroCount, &is_mcro_def, numberLine, fileInput, fileOutput)) != SUCCESS)
            return result;
        numberLine++;
    }
    fclose(fileInput);
    context->macroNameCount = macroCount;
    context->macroNames = calloc(MAX_MACROS, sizeof(char*));
    for (i = 0; i < macroCount; i++)
        context->macroNames[i] = my_strdup(macroTable[i].nameMacro);
    free_macro_table(macroTable, macroCount); 
    return SUCCESS;
}
int processSingleLine(CompilationContext *context, char *line, Macro *macroTable, int *macroCount, int *is_mcro_def, int numberLine, FILE *fileInput, FILE *fileOutput) {
    char line_copy[LINE_MAX_LENGTH+EXTRA_SPACE], *word = NULL;
    int err = SUCCESS, stat;
    strcpy(line_copy, line); 
    trim_start(line_copy);
    if (line_copy[0] == '\0' || line_copy[0] == ';') return SUCCESS;
    if ((word = get_word(line_copy, &err)) == NULL) return SUCCESS;
    /* Route line based on macro boundaries */
    if (strcmp(word, "mcro") == SUCCESS) {
        if ((stat = handleMacroDef(context, line_copy, macroTable, macroCount, numberLine)) == MACRO_FATAL_ERROR) { free(word); return FAILED_TO_PARSE; }
        if (stat == MACRO_DEF_STARTED) *is_mcro_def = TRUE;
    } else if (strcmp(word, "mcroend") == SUCCESS) {
        if (check_extra_text(line_copy)) printf("Error: extra text line %d\n", numberLine);
        if (*is_mcro_def) {
            *is_mcro_def = FALSE; 
            (*macroCount)++;
        } else {
            printf("line %d: Error: 'mcroend' encountered without a valid 'mcro' definition.\n", numberLine);
            free(word);
            return FAILED_TO_PARSE; 
        }
    } else if (*is_mcro_def) {
        if (appendMacroLine(macroTable, *macroCount, numberLine, line, fileInput) != SUCCESS) { free(word); return FAILED_TO_PARSE; }
    } else {
        if (expandOrPrint(word, macroTable, *macroCount, line, numberLine, fileOutput, context) == NOT_ENOUGH_MEMORY) {
            free(word);
            return FAILED_TO_PARSE;
        }
    }
    free(word);
    return SUCCESS;
}

BOOL validateLineLength(char *line, FILE *fileInput, int numberLine) {
    int c;
    if (strlen(line) > LINE_MAX_LENGTH && line[strlen(line) - 1] != '\n' && !feof(fileInput)) {
        printf("Error: Line %d is too long (exceeds %d characters)\n", numberLine, LINE_MAX_LENGTH);
        /* Flush remaining buffer characters */
        while ((c = fgetc(fileInput)) != '\n' && c != EOF);
        return FALSE;
    }
    return TRUE;
}

int handleMacroDef(CompilationContext *context, char *line_copy, Macro *macroTable, int *macroCount, int numberLine) {
    char *mcro_name;
    int error = SUCCESS;
    if (*macroCount >= MAX_MACROS) {
        printf("Error: Max macros (%d) exceeded at line %d\n", MAX_MACROS, numberLine);
        return MACRO_FATAL_ERROR; 
    }
    mcro_name = get_word(line_copy, &error);
    if (mcro_name == NULL || findMacro(mcro_name, macroTable, *macroCount) || isReservedWord(context, mcro_name)) {
        printf("Error: invalid macro name at line %d\n", numberLine);
        if (mcro_name) free(mcro_name);
        return MACRO_SKIP_LINE;
    }
    if (check_extra_text(line_copy)) printf("Error: extra text line %d\n", numberLine);
    addMacro(*macroCount, mcro_name, macroTable);
    free(mcro_name);
    return MACRO_DEF_STARTED;
}

BOOL appendMacroLine(Macro *macroTable, int macroCount, int numberLine, char *line, FILE *fileInput) {
    char *old = macroTable[macroCount].textMacro;
    char *temp;
    /* Reallocate macro body memory dynamically */
    temp = realloc(old, strlen(old) + strlen(line) + 1);
    if (temp == NULL) {
        printf("Fatal Error: Memory allocation failed at line %d\n", numberLine);
        free_macro_table(macroTable, macroCount);
        fclose(fileInput);
        return FAILED_TO_PARSE;
    }
    macroTable[macroCount].textMacro = temp;
    strcat(macroTable[macroCount].textMacro, line);    
    macroTable[macroCount].lineNumbers = realloc(macroTable[macroCount].lineNumbers, (macroTable[macroCount].lineCount + 1) * sizeof(int));
    macroTable[macroCount].lineNumbers[macroTable[macroCount].lineCount++] = numberLine;
    return SUCCESS;
}

int expandOrPrint(char *word, Macro *macroTable, int macroCount, char *line, int numberLine, FILE *fileOutput, CompilationContext *context) {
    int i , j;
    if (findMacro(word, macroTable, macroCount)) {
        for (i = 0; i < macroCount; i++) {
            if (macroTable[i].nameMacro != NULL && strcmp(macroTable[i].nameMacro, word) == SUCCESS) {
                fputs(macroTable[i].textMacro, fileOutput);
                for(j = 0; j < macroTable[i].lineCount; j++)
                    if (addLineToMap(context, macroTable[i].lineNumbers[j]) == NOT_ENOUGH_MEMORY)
                        return NOT_ENOUGH_MEMORY;
                break;
            }
        }
    }
    else {
        fprintf(fileOutput, "%s", line);
        if (addLineToMap(context, numberLine) == NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;
    }
    return SUCCESS;
}

BOOL findMacro(char* name, Macro* macroTable, int macroCount) {
    int i;
    if (name == NULL || macroTable == NULL) return FALSE;
    for (i = 0; i < macroCount; i++) 
        if (macroTable[i].nameMacro != NULL)
            if (strcmp(macroTable[i].nameMacro, name) == SUCCESS) 
                return TRUE;
    return FALSE;
}

void addMacro(int index, char* name, Macro* macroTable) {
    macroTable[index].nameMacro = malloc(strlen(name) + 1);
    if (macroTable[index].nameMacro != NULL) strcpy(macroTable[index].nameMacro, name);
    macroTable[index].textMacro = malloc(EMPTY_STRING_ALLOC);
    if (macroTable[index].textMacro != NULL) macroTable[index].textMacro[0] = '\0';
    macroTable[index].lineNumbers = NULL;
    macroTable[index].lineCount = 0;
}

void free_macro_table(Macro* macroTable, int macroCount) {
    int i;
    for (i = 0; i < macroCount; i++) {
        if (macroTable[i].nameMacro != NULL) free(macroTable[i].nameMacro);
        if (macroTable[i].textMacro != NULL) free(macroTable[i].textMacro);
        if (macroTable[i].lineNumbers != NULL) free(macroTable[i].lineNumbers);
        macroTable[i].nameMacro = NULL;
        macroTable[i].textMacro = NULL;
        macroTable[i].lineNumbers = NULL;
    }
}

int addLineToMap(CompilationContext *context, int originalLine) {
    if (context->lineMapCount == context->lineMapSize) {
        if (expandLineMapArraySize(context, originalLine) == NOT_ENOUGH_MEMORY) return NOT_ENOUGH_MEMORY;
    }
    context->lineMap[context->lineMapCount++] = originalLine;
    return SUCCESS;
}

