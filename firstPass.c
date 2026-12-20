#include "firstPass.h"
#include "firstPassLogic.h"
#include "utils.h"

int isThereALabel(CompilationContext *context, char **sentence, int lineNumber){
    char word[LINE_MAX_LENGTH+EXTRA_SPACE]; 
    int len;
    getLabel(word, *sentence);
    len=strlen(word);
    if(word[len-1] != ':')
        return NOT_A_LABEL;
    word[len-1] = '\0';
    if(!isalnum(word[strlen(word)-1]))
        return addError(context, "Label and colon must be linked, no special characters allowed.", lineNumber);
    *sentence = removeFirstWord(*sentence);
    return addLabel(context, word, lineNumber);
}

int handleDataDirective(CompilationContext *context, char* sentence, int lineNumber){
    int tempResult;
    if(*sentence == '\0')
        return addError(context, "Data directive requires a number.", lineNumber);
    if(*sentence == ',')
        return addError(context, "Data directive cannot start with a comma.", lineNumber);
    if((tempResult = addFirstNumberToDataArray(context, &sentence, lineNumber)) != SUCCESS)
        return tempResult;
        
    /* Loop over remaining comma-separated integers */
    while (*sentence != '\0'){
        if(checkCommaLogic(context, &sentence, lineNumber)!=SUCCESS)
            return FAILED_TO_PARSE;
        if(*sentence == '\0')
            return addError(context, "Data directive cannot end with a comma.", lineNumber);
        if((tempResult = addFirstNumberToDataArray(context, &sentence, lineNumber))!=SUCCESS)
            return tempResult;
    }
    return SUCCESS;
}

int handleStringDirective(CompilationContext *context, char* sentence, int lineNumber){
    int len = strlen(sentence);
    if (len < 2 || sentence[0] != '"' || sentence[len - 1] != '"')
        return addError(context, "String directive must start and end with a quotation mark.", lineNumber);
    sentence++;
    if(*sentence == '"')
        return addError(context, "String directive must contain at least one character.", lineNumber);
        
    /* Inject string characters into the data segment sequentially */
    while(*sentence != '"')
        if(addToDataArray(context, (short)(*(sentence++)), lineNumber)==NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;    
    if(!isEmptyLine(sentence+1))
        return addError(context, "String directive must contain only one string.", lineNumber);
    if(addToDataArray(context, (short)'\0', lineNumber)==NOT_ENOUGH_MEMORY)
        return NOT_ENOUGH_MEMORY;
    return SUCCESS;
}

int handleEntryDirective(CompilationContext *context, char* sentence, int lineNumber){
    int labelIndex;
    labelIndex = addLabel(context, sentence, lineNumber);
    if(labelIndex == FAILED_TO_PARSE)
        return FAILED_TO_PARSE;
    if(context->labels[labelIndex].attributes & ENTRY_ATTRIBUTE)
        addWarning(context, "Label already defined as entry.", lineNumber);
    if(context->labels[labelIndex].attributes & EXTERNAL_ATTRIBUTE)
        return addError(context, "Label cant be defined as both entry and external.", lineNumber);
    if(context->labels[labelIndex].attributes == 0)
        context->labels[labelIndex].value = lineNumber;
    context->labels[labelIndex].attributes |= ENTRY_ATTRIBUTE;
    return SUCCESS;
}

int handleExternDirective(CompilationContext *context, char* sentence, int lineNumber){
    int labelIndex;
    labelIndex = addLabel(context, sentence, lineNumber);
    if(labelIndex == FAILED_TO_PARSE)
        return FAILED_TO_PARSE;
    if(context->labels[labelIndex].attributes == ENTRY_ATTRIBUTE)
        return addError(context, "Label cant be defined as both entry and external.", lineNumber);        
    if(context->labels[labelIndex].attributes != 0) {
        if (context->labels[labelIndex].attributes == EXTERNAL_ATTRIBUTE)
            return SUCCESS; 
        return addError(context, "Label already defined.", lineNumber);
    }
    context->labels[labelIndex].value=0;
    context->labels[labelIndex].attributes|=EXTERNAL_ATTRIBUTE;
    return SUCCESS;
}

int parseDirectiveSentence(CompilationContext *context, char *sentence, int lineNumber){
    int i;
    static struct {
        char *directiveName;
        int (*handler)(CompilationContext *context, char* sentence, int lineNumber);
    } directiveHandlers[] = {
        {".data", handleDataDirective},
        {".string", handleStringDirective},
        {".entry", handleEntryDirective},
        {".extern", handleExternDirective}
    };
    /* Match directive string against the table of valid handlers */
    for(i=0;i<sizeof(directiveHandlers)/sizeof(directiveHandlers[0]);i++)
        if(!strncmp(sentence, directiveHandlers[i].directiveName, strlen(directiveHandlers[i].directiveName))){
            sentence = removeFirstWord(sentence);
            if(sentence[0] == '\0')
                return addError(context, "Directive requires parameters.", lineNumber);
            return directiveHandlers[i].handler(context, sentence, lineNumber);
        }
    return addError(context, "Unknown directive.", lineNumber);
}

int parseInstructionSentence(CompilationContext *context, char *sentence, int lineNumber){
    Operand operandsAddressingModes[MAX_NUMBER_OF_OPERANDS]= {0};
    Function function;
    if(findFunction(context, sentence, &function, lineNumber)!=SUCCESS)
        return FAILED_TO_PARSE;
    sentence = removeFirstWord(sentence);
    if(findOperandAddressingMode(context, sentence, operandsAddressingModes, lineNumber)!=SUCCESS)
        return FAILED_TO_PARSE;
    if(isOperandAddressingModeValid(context, operandsAddressingModes, function, lineNumber))
        return FAILED_TO_PARSE;
        
    /* Execute instruction machine word encodings */
    if(addFunctionToInstractionWord(context, function, operandsAddressingModes, lineNumber)==NOT_ENOUGH_MEMORY)
        return NOT_ENOUGH_MEMORY;
    if(function.operands_count==2)
        if(addOperandInstructionWord(context, operandsAddressingModes[0], lineNumber)==NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;
    if(function.operands_count>=1)
        if(addOperandInstructionWord(context, operandsAddressingModes[1], lineNumber)==NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;
    return SUCCESS;
}

int parseSentence(CompilationContext *context, char *sentence, int lineNumber) {
    int labelIndex = isThereALabel(context, &sentence, lineNumber);
    if (labelIndex == NOT_ENOUGH_MEMORY || labelIndex == FAILED_TO_PARSE)
        return labelIndex;
    if (validateLabelUsage(context, labelIndex, sentence, lineNumber) != SUCCESS)
        return FAILED_TO_PARSE;
        
    /* Determine if line is an instruction or directive block */
    if (sentence[0] == '.') {
        if (labelIndex != NOT_A_LABEL) {
            if(!strncmp(sentence, ".extern", strlen(".extern")) || !strncmp(sentence, ".entry", strlen(".entry")))
                addWarning(context, "Label cant be defined before an extern or entry directive.", lineNumber);
            else
                updateLabelProperties(context, labelIndex, context->DC, DATA_ATTRIBUTE);
        }
        return parseDirectiveSentence(context, sentence, lineNumber);
    }
    updateLabelProperties(context, labelIndex, context->IC, CODE_ATTRIBUTE);
    return parseInstructionSentence(context, sentence, lineNumber);
}

int executeSentencesFromFile(CompilationContext *context, FILE *file1){
    char lineFromFile[LINE_MAX_LENGTH+EXTRA_SPACE];
    char *sentence;
    int sentenceRun, lineNumber;
    int currentAmLine = 0; 
    int len;
    while (fgets(lineFromFile, LINE_MAX_LENGTH+EXTRA_SPACE, file1) != NULL){
        sentence = skipSpaces(lineFromFile); 
        lineNumber = context->lineMap[currentAmLine++]; 
        len = strlen(sentence);
        while (len > 0 && (sentence[len - 1] == '\n' || sentence[len - 1] == '\r')) {
            sentence[len - 1] = '\0';
            len--;
        }
        if(!isStringValidLength(sentence, LINE_MAX_LENGTH)){
            (void)addError(context, "Sentence too long.", lineNumber);
            continue;
        }
        if(isEmptyLine(sentence))
            continue;
        if((sentenceRun = parseSentence(context, sentence, lineNumber)) == NOT_ENOUGH_MEMORY)
            return NOT_ENOUGH_MEMORY;
    }
    return SUCCESS;
}

int firstPass(CompilationContext *context, FILE *file1){
    int result = executeSentencesFromFile(context, file1);
    if(result == SUCCESS)
        updateLabelValues(context);
    return result==SUCCESS ? context->has_error : result;
}
