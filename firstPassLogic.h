#ifndef FIRST_PASS_LOGIC_H
#define FIRST_PASS_LOGIC_H

#include "globals.h"

/**
 * @brief Identifies if an operand uses immediate addressing.
 * @param context Compilation context.
 * @param operand Operand string.
 * @return SUCCESS or NOT_FOUND code.
 */
int isImmediate(CompilationContext *context, char *operand);

/**
 * @brief Identifies if an operand uses direct addressing.
 * @param context Compilation context.
 * @param operand Operand string.
 * @return SUCCESS or NOT_FOUND code.
 */
int isDirect(CompilationContext *context, char *operand);

/**
 * @brief Identifies if an operand uses relative addressing.
 * @param context Compilation context.
 * @param operand Operand string.
 * @return SUCCESS or NOT_FOUND code.
 */
int isRelative(CompilationContext *context, char *operand);

/**
 * @brief Identifies if an operand uses register addressing.
 * @param context Compilation context.
 * @param operand Operand string.
 * @return SUCCESS or NOT_FOUND code.
 */
int isRegister(CompilationContext *context, char *operand);

/**
 * @brief Validates label naming conventions.
 * @param context Compilation context.
 * @param labelName Name to check.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int isAcceptableLabelName(CompilationContext *context, char *labelName, int lineNumber);

/**
 * @brief Detects and assigns the correct addressing mode index.
 * @param context Compilation context.
 * @param operand Operand string.
 * @return Addressing mode index (0-3) or error.
 */
int assignOperandAddressingMode(CompilationContext *context, char* operand);

/**
 * @brief Builds the Operand structure for a given operand string.
 * @param context Compilation context.
 * @param operandStr Raw operand text.
 * @param target Output struct.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int processSingleOperand(CompilationContext *context, char *operandStr, Operand *target, int lineNumber);

/**
 * @brief Rearranges operands for single-operand commands.
 * @param operands Operand array.
 */
void shiftToDestinationOperand(Operand *operands);

/**
 * @brief Validates line trailing characters.
 * @param context Compilation context.
 * @param sentence Remaining text string.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int validateEndOfLine(CompilationContext *context, char *sentence, int lineNumber);

/**
 * @brief Computes addressing modes for multiple operands.
 * @param context Compilation context.
 * @param sentence Operands block string.
 * @param operands Target operand array.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int findOperandAddressingMode(CompilationContext *context, char* sentence, Operand *operands, int lineNumber);

/**
 * @brief Extracts the raw label substring.
 * @param label Buffer array.
 * @param sentence Sentence string.
 * @return Address of the buffer.
 */
char *getLabel(char label[], char *sentence);

/**
 * @brief Registers a new label entry in the table.
 * @param context Compilation context.
 * @param label Label string.
 * @param lineNumber Source line number.
 * @return Index of the new label.
 */
int addLabel(CompilationContext *context, char *label, int lineNumber);

/**
 * @brief Fetches and formats the mapped source line number.
 * @param sentence String.
 * @param lineNumber Output pointer.
 * @return Advancded string pointer.
 */
char *executeLineNumber(char *sentence, int *lineNumber);

/**
 * @brief Overwrites label properties (address, bitmask).
 * @param context Compilation context.
 * @param labelIndex Symbol table index.
 * @param address Numeric value.
 * @param attribute Bitmask flag.
 */
void updateLabelProperties(CompilationContext *context, int labelIndex, int address, int attribute);

/**
 * @brief Validates label logic against duplicates or empty declarations.
 * @param context Compilation context.
 * @param labelIndex Symbol table index.
 * @param sentence Remaining string.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int validateLabelUsage(CompilationContext *context, int labelIndex, char *sentence, int lineNumber);

/**
 * @brief Adds memory representation to the raw data segment.
 * @param context Compilation context.
 * @param data Numeric short.
 * @param lineNumber Source line number.
 * @return SUCCESS or error.
 */
int addToDataArray(CompilationContext *context, short data, int lineNumber);

/**
 * @brief Extracts number parameter and parses it into data space.
 * @param context Compilation context.
 * @param sentence Parameters string pointer.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int addFirstNumberToDataArray(CompilationContext *context, char **sentence, int lineNumber);

/**
 * @brief Validates addressing mode legality for given function.
 * @param context Compilation context.
 * @param operandsAddressingModes Modes applied.
 * @param function Opcode structure constraints.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int isOperandAddressingModeValid(CompilationContext *context, Operand *operandsAddressingModes, Function function, int lineNumber);

/**
 * @brief Assigns dynamic secondary words mapping to operand logic.
 * @param context Compilation context.
 * @param operand Analyzed operand struct.
 * @param lineNumber Source line number.
 * @return SUCCESS or memory error code.
 */
int addOperandInstructionWord(CompilationContext *context, Operand operand, int lineNumber);

/**
 * @brief Locates function struct by command string.
 * @param context Compilation context.
 * @param sentence Instruction string.
 * @param function Out struct pointer.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int findFunction(CompilationContext *context, char* sentence, Function *function, int lineNumber);

/**
 * @brief Locates standard index for instruction commands.
 * @param context Compilation context.
 * @param name Instruction name.
 * @param lineNumber Source line number.
 * @return Index or error.
 */
int findFunctionIndex(CompilationContext *context, char* name, int lineNumber);

/**
 * @brief Submits a compiled 16-bit word sequence to code memory array.
 * @param context Compilation context.
 * @param word Raw encoded short.
 * @param type Applicable ARE flags.
 * @param lineNumber Source line number.
 * @return SUCCESS or error.
 */
int addToInstructionWords(CompilationContext *context, short word, int type, int lineNumber);

/**
 * @brief Calculates machine bitmask configurations from components.
 * @param context Compilation context.
 * @param function Found function.
 * @param operandsAddressingModes Array of required mode logic.
 * @param lineNumber Source line number.
 * @return SUCCESS or error.
 */
int addFunctionToInstractionWord(CompilationContext *context, Function function, Operand *operandsAddressingModes, int lineNumber);

/**
 * @brief Modifies memory offsets for addresses mapped after code completion.
 * @param context Compilation context.
 */
void updateLabelValues(CompilationContext *context);

#endif
