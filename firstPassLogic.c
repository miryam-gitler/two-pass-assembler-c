#include "firstPassLogic.h"
#include "utils.h"

int isImmediate(CompilationContext *context, char *operand){
    char *index;
    if(*operand != '#')
        return OPERAND_ADDRESSING_NOT_FOUND;
    operand++;
    index = operand;
    if(*index == '-' || *index == '+')
        index++;
    if(*index == '\0')
        return FAILED_TO_PARSE;
    /* Verify string strictly follows numeric representation rules */
    while(*index != '\0'){ 
        if(!isdigit(*index))
            return FAILED_TO_PARSE;
        index++;
    }
    return SUCCESS;
}

int isDirect(CompilationContext *context, char *operand){
     int i=1;
    char *index = operand;
    if(!isStringValidLength(operand, LABEL_MAX_LENGTH))
        return OPERAND_ADDRESSING_NOT_FOUND;
    if(!isalpha(*index))
        return OPERAND_ADDRESSING_NOT_FOUND;
    while (*(index+i) != '\0')
        if(!isalnum(*(index + i++)))
            return OPERAND_ADDRESSING_NOT_FOUND;
    /* Eliminate conflicts with system keywords */
    if(isMacroName(context, operand) || isFunctionName(context, operand) || isRegisterName(operand) || isDirectiveName(operand))  
        return OPERAND_ADDRESSING_NOT_FOUND;
    return SUCCESS;
}

int isRelative(CompilationContext *context, char *operand){
    if(*operand!='%')
        return OPERAND_ADDRESSING_NOT_FOUND;
    operand++;
    return isDirect(context, operand);
}

int isRegister(CompilationContext *context, char *operand){
    return isRegisterName(operand) ? SUCCESS : OPERAND_ADDRESSING_NOT_FOUND;
}

int isAcceptableLabelName(CompilationContext *context, char *labelName, int lineNumber){
    int i=1;
    char *index = labelName;
    if(isStringValidLength(labelName, LABEL_MAX_LENGTH) == FALSE)
        return addError(context, "Label name exceeds maximum length.", lineNumber);
    if(!isalpha(*index))
        return addError(context, "Label name must start with an alphabetic character.", lineNumber);
    while (*(index+i) != '\0')
        if(!isalnum(*(index + i++)))
            return addError(context, "Label name must be alphanumeric.", lineNumber);
    if(isMacroName(context, labelName) || isFunctionName(context, labelName) || isRegisterName(labelName) || isDirectiveName(labelName))  
        return addError(context, "Label name cannot be a reserved keyword.", lineNumber);
    return SUCCESS;
}

int assignOperandAddressingMode(CompilationContext *context, char* operand){
    int i, managedToParseOperand;
    int (*addresingMode[])(CompilationContext *context, char* operand) = {
        isImmediate,
        isDirect,
        isRelative,
        isRegister,
    };
    /* Validate operand via pointer function loop */
    for(i=0; i<sizeof(addresingMode)/sizeof(addresingMode[0]); i++){
        managedToParseOperand = addresingMode[i](context, operand);
        if(managedToParseOperand == SUCCESS){
            return i;
        }
        if(managedToParseOperand == FAILED_TO_PARSE)
            return FAILED_TO_PARSE;
    } 
    return FAILED_TO_PARSE;
}

void addUncoding(CompilationContext *context, char *uncoding){
    char *oldStr;
    char *newStr;
    /* Concatenate or create unresolved string dependencies */
    if(context->uncoding[context->IC - MEMORY_FIRST_ADDRESS] != NULL) {
        oldStr = context->uncoding[context->IC - MEMORY_FIRST_ADDRESS];
        newStr = malloc(strlen(oldStr) + strlen(uncoding) + 1);
        strcpy(newStr, oldStr);
        strcat(newStr, uncoding);
        free(oldStr); 
        context->uncoding[context->IC - MEMORY_FIRST_ADDRESS] = newStr;
    }
    else 
        context->uncoding[context->IC - MEMORY_FIRST_ADDRESS] = my_strdup(uncoding);
}

int processSingleOperand(CompilationContext *context, char *operandStr, Operand *target, int lineNumber) {
    int mode = assignOperandAddressingMode(context, operandStr);
    if (mode == FAILED_TO_PARSE)
        return addError(context, "Invalid operand.", lineNumber);
    target->addressingMode = mode;
    strcpy(target->name, operandStr);
    return SUCCESS;
}

void shiftToDestinationOperand(Operand *operands) {
    operands[1] = operands[0]; 
    operands[0].addressingMode = -1;
    operands[0].name[0] = '\0';
}

int validateEndOfLine(CompilationContext *context, char *sentence, int lineNumber) {
    sentence = skipSpaces(sentence);
    if (isEmptyLine(sentence))
        return SUCCESS;
    if (sentence[strlen(sentence) - 1] == ',')
        return addError(context, "Unnecessary comma at end of line.", lineNumber);
    return addError(context, "Extra text after operands.", lineNumber);
}

int findOperandAddressingMode(CompilationContext *context, char* sentence, Operand *operands, int lineNumber) {
    char firstOperand[OPERAND_MAX_LENGTH], secondOperand[OPERAND_MAX_LENGTH];
    sentence = executeFirstWord(firstOperand, sentence);
    if (isEmptyLine(firstOperand)) return SUCCESS;
    if (processSingleOperand(context, firstOperand, &operands[0], lineNumber) != SUCCESS)
        return FAILED_TO_PARSE;
    sentence = skipSpaces(sentence);
    if (isEmptyLine(sentence)) {
        shiftToDestinationOperand(operands);
        return SUCCESS;
    }
    if (checkCommaLogic(context, &sentence, lineNumber) != SUCCESS)
        return FAILED_TO_PARSE;
    sentence = executeFirstWord(secondOperand, sentence);
    if (processSingleOperand(context, secondOperand, &operands[1], lineNumber) != SUCCESS)
        return FAILED_TO_PARSE;
    return validateEndOfLine(context, sentence, lineNumber);
}

char *getLabel(char label[], char *sentence) {
    int i = 0;
    while (sentence[i] != '\0' && !isspace((unsigned char)sentence[i]) && (i == 0 || sentence[i-1] != ':')) {
        label[i] = sentence[i];
        i++;
    }
    label[i] = '\0';
    return label; 
}

int addLabel(CompilationContext *context, char *label, int lineNumber){
    Label newLabel;
    int labelIndex;
    newLabel.name = my_strdup(label);
    newLabel.value = 0;
    newLabel.attributes = 0;
    if(isAcceptableLabelName(context, label, lineNumber) != SUCCESS)
        return FAILED_TO_PARSE;
    labelIndex = getLabelIndex(context, label);
    if(labelIndex != NOT_A_LABEL)
        return labelIndex;
    if(context->labelsCount == context->labelsSize)
        if(expandLabelArraySize(context, lineNumber) == NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;
    context->labels[context->labelsCount] = newLabel;
    return context->labelsCount++;
}

char *executeLineNumber(char *sentence, int *lineNumber){
    char lineNumberStr[EXTRA_SPACE_FOR_LINE_NUMBER];
    sentence = executeFirstWord(lineNumberStr, sentence);
    if(lineNumberStr[0] == '\0' || lineNumberStr[strlen(lineNumberStr)-1] != '.'){
        *lineNumber = INVALID_LINE_NUMBER;
        return sentence;
    }
    lineNumberStr[strlen(lineNumberStr)-1] = '\0';
    *lineNumber = atoi(lineNumberStr);
    return sentence;
}

void updateLabelProperties(CompilationContext *context, int labelIndex, int address, int attribute) {
    if (labelIndex == NOT_A_LABEL) return;
    context->labels[labelIndex].value = address;
    context->labels[labelIndex].attributes |= attribute;
}

int validateLabelUsage(CompilationContext *context, int labelIndex, char *sentence, int lineNumber) {
    if (labelIndex == NOT_A_LABEL) return SUCCESS;
    if (isEmptyLine(sentence))
        return addError(context, "No content after label.", lineNumber);   
    if (context->labels[labelIndex].attributes & (CODE_ATTRIBUTE | DATA_ATTRIBUTE | EXTERNAL_ATTRIBUTE))
        return addError(context, "Label name already exists.", lineNumber);
    return SUCCESS;
}

int addToDataArray(CompilationContext *context, short data, int lineNumber){
    if(context->DC == context->dataSize)
        if(expandDataArraySize(context, lineNumber) == NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;
    context->data[context->DC++] = (data & DATA_MASK);
    return SUCCESS;
}

int addFirstNumberToDataArray(CompilationContext *context, char **sentence, int lineNumber){
    char numberStr[MAX_DATA_PARAMETER_LENGTH];
    *sentence = executeFirstWord(numberStr, *sentence);
    if(!isStrValidNumber(numberStr)){
        if(*numberStr ==',')
            return addError(context, "Data directive must be separated by only one comma.", lineNumber);
        return addError(context, "Data directive must contain only whole numbers.", lineNumber);
    }
    if(addToDataArray(context, atoi(numberStr), lineNumber)==NOT_ENOUGH_MEMORY)
        return NOT_ENOUGH_MEMORY;
    *sentence = skipSpaces(*sentence);
    return SUCCESS;
}

int isOperandAddressingModeValid(CompilationContext *context, Operand *operandsAddressingModes, Function function, int lineNumber){
    if(function.operands_count == 0 && (operandsAddressingModes[0].name[0] != '\0' || operandsAddressingModes[1].name[0] != '\0'))
        return addError(context, "Function does not take operands.", lineNumber);
    if(function.operands_count == 1 && (operandsAddressingModes[0].name[0] != '\0' || operandsAddressingModes[1].name[0] == '\0'))
        return addError(context, "Function requires exactly one operand.", lineNumber);
    if(function.operands_count == 2 && (operandsAddressingModes[0].name[0] == '\0' || operandsAddressingModes[1].name[0] == '\0'))
        return addError(context, "Function requires exactly two operands.", lineNumber);
    
    if(operandsAddressingModes[0].name[0] != '\0' && function.allowed_addressing_modes[0][operandsAddressingModes[0].addressingMode] == 0)
        return addError(context, "Invalid addressing mode for source operand of function.", lineNumber);
    if(operandsAddressingModes[1].name[0] != '\0' && function.allowed_addressing_modes[1][operandsAddressingModes[1].addressingMode] == 0)
        return addError(context, "Invalid addressing mode for destination operand of function.", lineNumber);
    return SUCCESS;
}

int addOperandInstructionWord(CompilationContext *context, Operand operand, int lineNumber){
    int result;
    if(operand.addressingMode == 0)
        return addToInstructionWords(context, (short) atoi(operand.name+1), A_TYPE, lineNumber);
    
    /* Save unresolved label strings into uncoding array for the second pass */
    if(operand.addressingMode == 1) {
        result = addToInstructionWords(context, (short) SPACE_SAVER, R_TYPE, lineNumber);
        context->uncoding[context->IC - 1 - MEMORY_FIRST_ADDRESS] = my_strdup(operand.name);
        return result;
    }
    if(operand.addressingMode == 2) {
        result = addToInstructionWords(context, (short) SPACE_SAVER, A_TYPE, lineNumber);
        context->uncoding[context->IC - 1 - MEMORY_FIRST_ADDRESS] = my_strdup(operand.name);
        return result;
    }
    if(operand.addressingMode == 3)
        return addToInstructionWords(context, (short) 1<<(operand.name[1]-'0'), A_TYPE, lineNumber);
    return SUCCESS;
}

int findFunction(CompilationContext *context, char* sentence, Function *function, int lineNumber){
    char functionName[LINE_MAX_LENGTH];
    int functionIndex;
    sentence = executeFirstWord(functionName, sentence);
    functionIndex = findFunctionIndex(context, functionName, lineNumber);
    if(functionIndex == FAILED_TO_PARSE)
        return FAILED_TO_PARSE;
    *function = context->functions[functionIndex];
    return SUCCESS;
}

int findFunctionIndex(CompilationContext *context, char* name, int lineNumber){
    int i;
    for(i = 0; i < FUNCTIONS_ARRAY_SIZE; i++)
        if(!strcmp(context->functions[i].name, name))
            return i;
    return addError(context, "Function not found.", lineNumber);
}

int addToInstructionWords(CompilationContext *context, short word, int type, int lineNumber){
    if((context->IC - MEMORY_FIRST_ADDRESS) == context->instructionWordsSize)
        if(expandInstractionWordsArraySize(context, lineNumber) == NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;
    context->instructionWords[context->IC++ - MEMORY_FIRST_ADDRESS] = (word & DATA_MASK) | ((type & TYPE_MASK) << TYPE_BIT_OFFSET);
    return SUCCESS;
}

int addFunctionToInstractionWord(CompilationContext *context, Function function, Operand *operandsAddressingModes, int lineNumber) {
    unsigned short word = 0;
    /* Encode opcode and funct flags via bitwise shifts */
    word |= (function.funct & TYPE_MASK) << FUNCTION_FUNCT_SHIFT;
    word |= (function.opcode & TYPE_MASK) << FUNCTION_OPCODE_SHIFT;
    
    if (function.operands_count == NUM_OPERANDS_2) {
        word |= (operandsAddressingModes[0].addressingMode & ADDRESSING_MODE_MASK) << OPERAND1_ADDRESSING_MODE_SHIFT;
        word |= (operandsAddressingModes[1].addressingMode & ADDRESSING_MODE_MASK);
    }
    else if (function.operands_count == NUM_OPERANDS_1)
        word |= (operandsAddressingModes[1].addressingMode & ADDRESSING_MODE_MASK);
    return addToInstructionWords(context, (short)word, A_TYPE, lineNumber);
}

void updateLabelValues(CompilationContext *context){
    int i;
    /* Append IC offset to data-bound labels */
    for(i=0;i<context->labelsCount;i++)
        if(context->labels[i].attributes & DATA_ATTRIBUTE)
            context->labels[i].value = context->labels[i].value + context->IC;
}
