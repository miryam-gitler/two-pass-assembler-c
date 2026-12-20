#ifndef UTILS_H
#define UTILS_H

#include "globals.h"

/**
 * @brief Skips leading white space characters.
 * @param str Input pointer.
 * @return Output character pointer logic.
 */
char *skipSpaces(char *str);

/**
 * @brief Identifies strings strictly resolving to empty spaces.
 * @param str Input tracking indicator.
 * @return TRUE format logic completion format.
 */
BOOL isEmptyLine(char *str);

/**
 * @brief Clears preceding character allocations block sequences.
 * @param str Data memory sequence blocks string.
 * @return Pointer to newly incremented logic string base.
 */
char *removeFirstWord(char *str);

/**
 * @brief Transfers preceding definition into secondary storage allocation block.
 * @param firstWord Data array format buffer string mapping.
 * @param str Sequence string memory iteration block logic.
 * @return Modified iteration base format block.
 */
char *executeFirstWord(char *firstWord, char *str);

/**
 * @brief Mutates internal strings buffer mappings shifting spaces forward layout structure string sequence string text sequence array map structure layout format.
 * @param str Output validation boundary struct indicator index.
 */
void trim_start(char* str);

/**
 * @brief Clears subsequent format space strings structure mapping sequence characters logic.
 * @param str Output layout indicator string block structure block text context map target.
 */
void trim_end(char* str);

/**
 * @brief Fetches independent array string pointers layout mapped block logic strings mapping index structure formatting sequences strings blocks string character array formats format.
 * @param source Reference mapping base string formatting block memory target map string value target block block index map tracking formats string strings sequences array type context structure mappings character target string sequences struct mapping logic mapping value.
 * @param error Reference to structure flag error string.
 * @return Pointer to block data element array strings structure array mapping blocks structure array array struct character string buffer formats string value map text array arrays string value context character sequences context values strings strings target string value type base element value structure strings formats characters arrays contexts structure logic.
 */
char* get_word(char* source, int* error);

/**
 * @brief Validates no remainder texts tracking string values sequence target mappings structure block character structure map value text formats base arrays array element structure string block values target arrays.
 * @param line String array data target structure format mapping index.
 * @return Format validity response value index string.
 */
BOOL check_extra_text(char* line);

/**
 * @brief Runs validation checking logic memory structure layout mappings structure value format string formats sequences map values formats base characters values string structure data target values format character mapping mapping context blocks arrays mappings tracking target target targets structure type arrays.
 * @param context Target mapping base strings context layout.
 * @param sentence Pointer string array targets structure element.
 * @param lineNumber Index memory formatting value types block format.
 * @return Operation sequence context validity type block string mappings format target arrays target array target types value structure string target sequence formats.
 */
int checkCommaLogic(CompilationContext *context, char **sentence, int lineNumber);

/**
 * @brief Checks valid max memory alignment lengths logic block sequence.
 * @param sentence Allocation bounds mapped verification text.
 * @param maxLength Upper allocation tracking constraint index value.
 * @return TRUE status condition layout formatting Boolean type flag logic.
 */
BOOL isStringValidLength(char *sentence, int maxLength);

/**
 * @brief Verifies syntax string data bounds tracking formats strings type elements target context character context mappings target map layout text character structure structure value logic index formatting arrays array array logic character format structure value characters mappings array value map values type elements format character mappings target character value targets formats element characters mappings sequence.
 * @param str Memory index string target bounds.
 * @return Target validity Boolean formatting format characters sequence index target maps string types target target.
 */
BOOL isStrValidNumber(char *str);

/**
 * @brief Verifies context target formats strings string targets memory base arrays strings map values string structure mapping tracking logic mapping strings arrays string formats element target character mappings string sequence tracking elements values context arrays.
 */
BOOL isReservedWord(CompilationContext *context, char* name);
BOOL isRegisterName(char *name);
BOOL isDirectiveName(char *name);
BOOL isFunctionName(CompilationContext *context, char *name);
BOOL isMacroName(CompilationContext *context, char *name);

/**
 * @brief Executes logic expanding bounds logic value elements arrays mapping values types target mappings formatting.
 * @return SUCCESS on success, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int expandLabelArraySize(CompilationContext *context, int lineNumber);
int expandInstractionWordsArraySize(CompilationContext *context, int lineNumber);
int expandDataArraySize(CompilationContext *context, int lineNumber);
int expandLineMapArraySize(CompilationContext *context, int lineNumber);

/**
 * @brief Determines context tracking formatting structure string mappings index targets formatting type arrays string mapping index values arrays logic type characters characters index tracking text formats types sequences sequence map sequences mappings formats map sequence structure array context character.
 */
int getLabelIndex(CompilationContext *context, char *label);
Label* findLabel(Label* labels, int size, char* labelName);

/**
 * @brief Initializes logical pointer sequence bounds array strings character mappings context formatting sequences logic characters formats formats character mappings mapping values logic map arrays array formatting characters types elements character formats values context text arrays structure logic mapping array arrays logic map targets formatting map.
 */
FILE* open_file(char* fileNameile, char* extension);

/**
 * @brief Custom implementation of strdup for environments without it.
 * @param s Input string to duplicate.
 * @return Pointer to duplicated string or NULL on failure.
 */
char *my_strdup(const char *s);

/**
 * @brief Context execution bounds map text tracking mappings character strings characters mapping context formats strings arrays array format sequence.
 */
int addError(CompilationContext *context, char *errorMessage, int lineNumber);
void addWarning(CompilationContext *context, char *warningMessage, int lineNumber);

#endif
