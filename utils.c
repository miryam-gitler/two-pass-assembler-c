#include "utils.h"

char *skipSpaces(char *str) {
    while (isspace((unsigned char)*str)) str++;
    return str;
}

BOOL isEmptyLine(char *str) {
    return *skipSpaces(str) == '\0';
}

char *removeFirstWord(char *str) {
    char *p = str;
    while (*p && !isspace((unsigned char)*p)) p++;
    return skipSpaces(p); 
}

char *executeFirstWord(char *firstWord, char *str) {
    char *p = str;
    int i = SUCCESS;
    while (*p && isspace((unsigned char)*p)) p++;
    while (*p && !isspace((unsigned char)*p)) firstWord[i++] = *p++;
    firstWord[i] = '\0';
    
    /* Handle trailing commas on words */
    if (i > SUCCESS && firstWord[i-1] == ',') {
        firstWord[i-1] = '\0';  
        p--;                
    }
    return skipSpaces(p); 
}

void trim_start(char* str) {
    int start = SUCCESS;
    if (str == NULL || *str == '\0') return;
    while (str[start] != '\0' && isspace((unsigned char)str[start])) start++;
    if (start > SUCCESS) memmove(str, str + start, strlen(str + start) + 1);
}

void trim_end(char* str) {
    int end;
    if (str == NULL || *str == '\0') return;
    end = strlen(str) - 1;
    while (end >= SUCCESS && isspace((unsigned char)str[end])) {
        str[end] = '\0';
        end--;
    }
}

char* get_word(char* source, int* error) {
    int word_len = SUCCESS, i;
    char* new_word;
    trim_start(source);
    if (source[0] == '\0') return NULL;
    while (source[word_len] != '\0' && !isspace((unsigned char)source[word_len])) word_len++;
    
    /* Allocate exact required memory for the new word */
    new_word = (char*)malloc((word_len + 1) * sizeof(char));
    if (new_word == NULL) { *error = FAILED_TO_PARSE; return NULL; }
    for (i = 0; i < word_len; i++) new_word[i] = source[i];
    new_word[word_len] = '\0';
    memmove(source, source + word_len, strlen(source + word_len) + 1);
    trim_start(source);
    return new_word;
}

BOOL check_extra_text(char* line) {
    int error = SUCCESS;
    char* word = get_word(line, &error);
    if (word != NULL) {
        free(word);
        return TRUE;
    }
    return FALSE;
}

int checkCommaLogic(CompilationContext *context, char **sentence, int lineNumber){
    if(**sentence != ',' && **sentence != '\0')
        return addError(context, "Parameters must be separated by a comma.", lineNumber);
    if(**sentence == ',') (*sentence)++;
    *sentence = skipSpaces(*sentence);
    return SUCCESS;
}

BOOL isStringValidLength(char *sentence, int maxLength) {
    int length = strlen(sentence);
    if (length > SUCCESS && sentence[length - 1] == '\n') {
        sentence[length - 1] = '\0';
        length--;
    }
    return (length <= maxLength);
}

BOOL isStrValidNumber(char *str){
    if (*str == '+' || *str == '-') str++;
    if (*str == '\0') return FALSE;
    while (*str != '\0') {
        if (!isdigit(*str)) return FALSE;
        str++;
    }
    return TRUE;
}

BOOL isReservedWord(CompilationContext *context, char* name) {
    return isFunctionName(context, name) || isDirectiveName(name) || isRegisterName(name) || isMacroName(context, name);
}

BOOL isRegisterName(char *name){
    return strlen(name) == EXTRA_SPACE && name[0] == 'r' && name[1] >= '0' && name[1] <= '7';
}

BOOL isDirectiveName(char *name){
    return !strcmp(name, "data") || !strcmp(name, "string") || !strcmp(name, "entry") || !strcmp(name, "extern");
}

BOOL isFunctionName(CompilationContext *context, char *name){
    int i;
    for(i = 0; i < FUNCTIONS_ARRAY_SIZE; i++)
        if(strcmp(context->functions[i].name, name) == SUCCESS) return TRUE; 
    return FALSE;
}

BOOL isMacroName(CompilationContext *context, char *name){
    int i;
    for(i=0;i<context->macroNameCount;i++)
        if(strcmp(context->macroNames[i], name) == SUCCESS) return TRUE; 
    return FALSE;
}

int expandLabelArraySize(CompilationContext *context, int lineNumber){
    context->labelsSize *= DOUBLE;
    context->labels = (Label *)realloc(context->labels, (context->labelsSize) * sizeof(Label));
    if (context->labels == NULL) {
        addError(context, "Memory allocation failed for labels.", lineNumber);
        return NOT_ENOUGH_MEMORY;
    }
    return SUCCESS;
}

int expandInstractionWordsArraySize(CompilationContext *context, int lineNumber){
    context->instructionWords = (short *)realloc(context->instructionWords, (context->instructionWordsSize) * DOUBLE * sizeof(short));
    context->uncoding = (char **)realloc(context->uncoding, (context->instructionWordsSize) * DOUBLE * sizeof(char*));
    if (context->instructionWords == NULL || context->uncoding == NULL) {
        addError(context, "Memory allocation failed for arrays.", lineNumber);
        return NOT_ENOUGH_MEMORY;
    }
    
    /* Zero initialize the newly allocated block for uncoding pointers */
    memset(context->uncoding + context->instructionWordsSize, SUCCESS, context->instructionWordsSize * sizeof(char*));
    context->instructionWordsSize *= DOUBLE;
    return SUCCESS;
}

int expandDataArraySize(CompilationContext *context, int lineNumber){
    context->dataCount += max(context->dataCount, MAX_MEMORY_SIZE - context->dataCount - (context->IC - MEMORY_FIRST_ADDRESS));
    context->data = (short *)realloc(context->data, context->dataCount * sizeof(short));
    if (context->data == NULL) {
        addError(context, "Memory allocation failed for data words.", lineNumber);
        return NOT_ENOUGH_MEMORY;
    }
    context->dataSize = context->dataCount;
    return SUCCESS;
}

int expandLineMapArraySize(CompilationContext *context, int lineNumber){
    context->lineMap = (int *)realloc(context->lineMap, (context->lineMapSize) * DOUBLE * sizeof(int));
    if (context->lineMap == NULL) {
        addError(context, "Memory allocation failed for line map.", lineNumber);
        return NOT_ENOUGH_MEMORY;
    }
    context->lineMapSize *= DOUBLE;
    return SUCCESS;
}

int getLabelIndex(CompilationContext *context, char *label) {
    Label* labelPointer = findLabel(context->labels, context->labelsCount, label);
    if (labelPointer == NULL) return NOT_A_LABEL;
    return (int)(labelPointer - context->labels); 
}

Label* findLabel(Label* labels, int size, char* labelName) {
    int i;
    if (labels == NULL || labelName == NULL || size <= SUCCESS) return NULL;
    for (i = 0; i < size; i++) {
        if (strcmp(labels[i].name, labelName) == SUCCESS) return &labels[i]; 
    }
    return NULL;
}

FILE* open_file(char* fileNameile, char* extension) {
    FILE* filePtr;
    char* fullfileName = (char*)malloc(strlen(fileNameile) + strlen(extension) + 1);
    if (fullfileName == NULL) return NULL;
    
    strcpy(fullfileName, fileNameile);
    strcat(fullfileName, extension);
    filePtr = fopen(fullfileName, "w");
    free(fullfileName);
    return filePtr;
}

char *my_strdup(const char *s) {
    char *copy;
    if (s == NULL) return NULL;
    copy = (char *)malloc(strlen(s) + 1);
    if (copy != NULL) {
        strcpy(copy, s);
    }
    return copy;
}

int addError(CompilationContext *context, char *errorMessage, int lineNumber){
    printf("line %d: Error: %s\n \n", lineNumber, errorMessage);
    context->has_error = TRUE;
    return FAILED_TO_PARSE;
}

void addWarning(CompilationContext *context, char *warningMessage, int lineNumber){
    printf("line %d: Warning: %s\n", lineNumber, warningMessage);
}
