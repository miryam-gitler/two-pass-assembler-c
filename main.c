#include "globals.h"
#include "pre_assembler.h"
#include "firstPass.h"
#include "second_pass.h"
#include "utils.h"
#include "main.h"

int main(int argc, char *argv[]) {
    int i;
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <fileName1> <fileName2> ...\n", argv[0]);
        return FAILED_TO_PARSE;
    }
    
    /* Process each command line argument as a separate target file */
    for (i = 1; i < argc; i++){
        if (processSingleFile(argv[i]) == NOT_ENOUGH_MEMORY) {
            printf("Error: Memory allocation failed while processing %s\n", argv[i]);
            return FAILED_TO_PARSE;
        }
        printf("\n");
    }
    return SUCCESS;
}

int processSingleFile(char *baseName) {
    CompilationContext context;
    int result;
    char as_fileName[MAX_FILENAME_LEN];
    char am_fileName[MAX_FILENAME_LEN];

    sprintf(as_fileName, "%s.as", baseName);
    sprintf(am_fileName, "%s.am", baseName);
    printf("Processing file: %s\n", as_fileName);
    if(contextInitialization(&context) == NOT_ENOUGH_MEMORY)
        return NOT_ENOUGH_MEMORY;

    /* Phase 1: Macro Pre-processing */
    if ((result = runPreAssembler(as_fileName, am_fileName, &context)) != SUCCESS) {
        freeMemory(&context);
        return result;
    }
    
    /* Phase 2: First Pass */
    if ((result = runFirstPass(am_fileName, &context, baseName)) != SUCCESS) {
        freeMemory(&context);
        return result;
    }
    
    /* Phase 3: Second Pass */
    runSecondPass(baseName, &context);
    
    freeMemory(&context);
    printf("Finished processing %s\n", baseName);
    return SUCCESS;
}

int runPreAssembler(char *as_fileName, char *am_fileName, CompilationContext *context) {
    FILE *am_file_write = fopen(am_fileName, "w");
    int parseResult = process_macros(as_fileName, am_file_write, context);
    
    if (!am_file_write) {
        printf("Error: Could not create output file %s\n", am_fileName);
        return FAILED_TO_PARSE;
    }
    fclose(am_file_write); 
    
    if (parseResult != SUCCESS) { 
        printf("Pre-assembler failed for %s\n", as_fileName);
        return parseResult;
    }
    printf("Pre-assembler finished successfully for %s\n", as_fileName);
    return SUCCESS;
}

int runFirstPass(char *am_fileName, CompilationContext *context, char *baseName) {
    FILE *am_file_read = fopen(am_fileName, "r");
    int parseResult = firstPass(context, am_file_read);
    
    if (!am_file_read) {
        printf("Error: Could open file %s for first pass\n", am_fileName);
        return FAILED_TO_PARSE;
    }
    fclose(am_file_read);
    
    /* Halt if critical parsing errors were encountered */
    if (parseResult != SUCCESS || context->has_error) {
        printf("First pass failed for %s. Skipping second pass.\n", baseName);
        return parseResult;
    }
    printf("First pass finished successfully for %s\n", baseName);
    return SUCCESS;
}

void runSecondPass(char *baseName, CompilationContext *context) {
    second_pass(context, baseName);
    printf("Second pass finished for %s\n", baseName);
}

/* Internal helper for function definition mapping in ISO C90 */
void setFunction(Function *f, char *name, int opcode, int funct, int operands_count, 
                 BOOL src0, BOOL src1, BOOL src2, BOOL src3, 
                 BOOL dst0, BOOL dst1, BOOL dst2, BOOL dst3) {
    f->name = name;
    f->opcode = opcode;
    f->funct = funct;
    f->operands_count = operands_count;
    f->allowed_addressing_modes[0][0] = src0;
    f->allowed_addressing_modes[0][1] = src1;
    f->allowed_addressing_modes[0][2] = src2;
    f->allowed_addressing_modes[0][3] = src3;
    f->allowed_addressing_modes[1][0] = dst0;
    f->allowed_addressing_modes[1][1] = dst1;
    f->allowed_addressing_modes[1][2] = dst2;
    f->allowed_addressing_modes[1][3] = dst3;
}

void functionsInitialization(CompilationContext *context) {
    setFunction(&context->functions[0], "mov", OPCODE_MOV, FUNCT_NONE, NUM_OPERANDS_2, TRUE, TRUE, FALSE, TRUE,  FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[1], "cmp", OPCODE_CMP, FUNCT_NONE, NUM_OPERANDS_2, TRUE, TRUE, FALSE, TRUE,  TRUE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[2], "add", OPCODE_ADD, FUNCT_ADD,  NUM_OPERANDS_2, TRUE, TRUE, FALSE, TRUE,  FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[3], "sub", OPCODE_SUB, FUNCT_SUB,  NUM_OPERANDS_2, TRUE, TRUE, FALSE, TRUE,  FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[4], "lea", OPCODE_LEA, FUNCT_NONE, NUM_OPERANDS_2, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[5], "clr", OPCODE_CLR, FUNCT_CLR,  NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[6], "not", OPCODE_NOT, FUNCT_NOT,  NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[7], "inc", OPCODE_INC, FUNCT_INC,  NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[8], "dec", OPCODE_DEC, FUNCT_DEC,  NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[9], "jmp", OPCODE_JMP, FUNCT_JMP,  NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE);
    setFunction(&context->functions[10], "bne", OPCODE_BNE, FUNCT_BNE, NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE);
    setFunction(&context->functions[11], "jsr", OPCODE_JSR, FUNCT_JSR, NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE);
    setFunction(&context->functions[12], "red", OPCODE_RED, FUNCT_NONE, NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[13], "prn", OPCODE_PRN, FUNCT_NONE, NUM_OPERANDS_1, FALSE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE, TRUE);
    setFunction(&context->functions[14], "rts", OPCODE_RTS, FUNCT_NONE, NUM_OPERANDS_0, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE);
    setFunction(&context->functions[15], "stop", OPCODE_STOP, FUNCT_NONE, NUM_OPERANDS_0, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE);
}

int contextInitialization(CompilationContext *context) {
    if((context->instructionWords = calloc(INITIAL_ARRAY_SIZE, sizeof(short))) == NULL) {
        printf("Error: Failed to allocate memory for instruction words.\n");
        return NOT_ENOUGH_MEMORY;
    }
    if ((context->uncoding = calloc(INITIAL_ARRAY_SIZE, sizeof(char*))) == NULL) {
        printf("Error: Failed to allocate memory for uncoding array.\n");
        return NOT_ENOUGH_MEMORY;
    }
    context->IC = MEMORY_FIRST_ADDRESS;
    context->instructionWordsSize = INITIAL_ARRAY_SIZE;
    if ((context->labels = calloc(INITIAL_ARRAY_SIZE, sizeof(Label))) == NULL) {
        printf("Error: Failed to allocate memory for labels array.\n");
        return NOT_ENOUGH_MEMORY;
    }
    context->labelsCount = 0;
    context->labelsSize = INITIAL_ARRAY_SIZE;
    if((context->data = calloc(INITIAL_ARRAY_SIZE, sizeof(short))) == NULL) {
        printf("Error: Failed to allocate memory for data array.\n");
        return NOT_ENOUGH_MEMORY;
    }
    context->DC = 0;
    context->dataSize = INITIAL_ARRAY_SIZE;
    context->dataCount = 0; 
    context->macroNames = NULL;
    context->macroNameCount = 0;
    context->has_error = 0;
    if((context->lineMap = calloc(INITIAL_ARRAY_SIZE, sizeof(int))) == NULL) {
        printf("Error: Failed to allocate memory for line map.\n");
        return NOT_ENOUGH_MEMORY;
    }
    context->lineMapSize = INITIAL_ARRAY_SIZE;
    context->lineMapCount = 0;
    functionsInitialization(context);
    return SUCCESS;
}

void freeMemory(CompilationContext *context){
    int i;    
    free(context->instructionWords);
    free(context->data);
    free(context->lineMap);
    
    if (context->uncoding) {
        for (i = 0; i < context->IC - MEMORY_FIRST_ADDRESS; i++)
            free(context->uncoding[i]);
        free(context->uncoding);
    }
    
    if (context->labels) {
        for (i = 0; i < context->labelsCount; i++)
            free(context->labels[i].name); 
        free(context->labels);
    }
    
    if (context->macroNames) {
        for (i = 0; i < context->macroNameCount; i++)
            free(context->macroNames[i]);
        free(context->macroNames);
    }
}

/*
gcc -g -Wall main.c pre_assembler.c firstPass.c firstPassLogic.c utils.c second_pass.c -o assembler && ./assembler test1 test2 test3 test4 test5
gcc -g -Wall -fsanitize=address main.c pre_assembler.c firstPass.c firstPassLogic.c utils.c second_pass.c -o assembler && ./assembler test1 test2 test3 test4 test5
gcc -g -Wall -ansi -pedantic -fsanitize=address main.c pre_assembler.c firstPass.c firstPassLogic.c utils.c second_pass.c -o assembler && ./assembler test5 file1 tester3
*/
