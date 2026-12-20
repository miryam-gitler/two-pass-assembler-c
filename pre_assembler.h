#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H

#include "globals.h"

/**
 * @brief Searches for a macro by name in the existing table.
 * @param name Name of the macro.
 * @param macroTable Table of defined macros.
 * @param macroCount Current number of macros.
 * @return TRUE if macro exists, FALSE otherwise.
 */
BOOL findMacro(char* name, Macro* macroTable, int macroCount);

/**
 * @brief Allocates and adds a new macro definition entry.
 * @param index Insertion index in the table.
 * @param name Identifier of the new macro.
 * @param macroTable Array storing macros.
 */
void addMacro(int index, char* name, Macro* macroTable);

/**
 * @brief Deallocates memory used by the macro table.
 * @param macroTable Target macro array.
 * @param macroCount Number of items to free.
 */
void free_macro_table(Macro* macroTable, int macroCount);

/**
 * @brief Verifies a line length does not exceed the allowed maximum.
 * @param line String to check.
 * @param fileInput Stream to flush if line is too long.
 * @param numberLine Current source line number.
 * @return TRUE if length is legal, FALSE otherwise.
 */
BOOL validateLineLength(char *line, FILE *fileInput, int numberLine);

/**
 * @brief Handles the initialization of a new macro block.
 * @param context Compilation context.
 * @param line_copy Source text of the definition line.
 * @param macroTable Table to store macro data.
 * @param macroCount Pointer to macro counter.
 * @param numberLine Source line number.
 * @return State code indicating success, fatal error, or line skip.
 */
int handleMacroDef(CompilationContext *context, char *line_copy, Macro *macroTable, int *macroCount, int numberLine);

/**
 * @brief Dynamically appends a string line to an active macro body.
 * @param macroTable Table containing active macro.
 * @param macroCount Index of active macro.
 * @param numberLine Source line number.
 * @param line Text to append.
 * @param fileInput File stream (closed on fatal errors).
 * @return TRUE if successful, FALSE on memory failure.
 */
BOOL appendMacroLine(Macro *macroTable, int macroCount, int numberLine, char *line, FILE *fileInput);

/**
 * @brief Primary entry point for the macro expansion phase.
 * @param fileName Source file path.
 * @param fileOutput Output file stream.
 * @param context Compilation context.
 * @return TRUE if phase completed cleanly, FALSE on errors.
 */
int process_macros(char* fileName, FILE* fileOutput, CompilationContext *context);

/**
 * @brief Routes a single line to definition or expansion logic.
 * @param context Compilation context.
 * @param line The string being processed.
 * @param macroTable Array of known macros.
 * @param macroCount Pointer to active macro count.
 * @param is_mcro_def State flag pointing to active definition.
 * @param numberLine Source line number.
 * @param fileInput Input file stream.
 * @param fileOutput Output file stream.
 * @return SUCCESS on success, FAILED_TO_PARSE on parsing errors, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int processSingleLine(CompilationContext *context, char *line, Macro *macroTable, int *macroCount, int *is_mcro_def, int numberLine, FILE *fileInput, FILE *fileOutput);

/**
 * @brief Replaces a macro call with its body, or prints the raw line.
 * @param word The first extracted word on the line.
 * @param macroTable Array of defined macros.
 * @param macroCount Number of macros.
 * @param line Original raw line string.
 * @param numberLine Source line number.
 * @param fileOutput Output stream for .am file.
 * @param context Compilation context.
 * @return SUCCESS on success, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int expandOrPrint(char *word, Macro *macroTable, int macroCount, char *line, int numberLine, FILE *fileOutput, CompilationContext *context);

/**
 * @brief Registers the original line number for accurate error tracing.
 * @param context Compilation context.
 * @param originalLine The line number in the original source file.
 * @return SUCCESS on success, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int addLineToMap(CompilationContext *context, int originalLine);

#endif
