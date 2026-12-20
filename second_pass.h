#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include "globals.h"

/**
 * @brief Embeds the final label address value into the instruction.
 * @param labelPtr Pointer to the loaded label.
 * @param line The current memory index.
 * @param instruction Pointer to instructions array block.
 * @param isRelative Defines mode applicability.
 * @param extFile Pointer to generated .ext log file.
 */
void applyLabelToInstruction(Label* labelPtr, int line, short* instruction, BOOL isRelative, FILE* extFile);

/**
 * @brief Verifies that declared entries exist within file blocks.
 * @param context Compilation context.
 * @return TRUE if validation succeeds.
 */
BOOL validateEntries(CompilationContext *context);

/**
 * @brief Computes identifying A/R/E bit character string.
 * @param inst Word sequence format block.
 * @return The corresponding logic char format.
 */
char getARETypeChar(short inst);

/**
 * @brief Verifies a label attribute conforms to valid properties map.
 * @param context Compilation context.
 * @param label Addressed label pointer.
 * @param lineNumber Source line number for error reporting.
 * @return Integer indicator result.
 */
int validate_label_attributes(CompilationContext *context, Label* label);

/**
 * @brief Master controller logic for final pass iteration.
 * @param context Compilation context.
 * @param fileNameile Baseline filename string.
 */
void second_pass(CompilationContext *context, char *fileNameile);

/**
 * @brief Loops through uncoding definitions replacing placeholders.
 * @param context Compilation context.
 * @param extFile Ext file mapping descriptor.
 * @return TRUE if parsing finished correctly.
 */
BOOL resolveLabels(CompilationContext *context, FILE *extFile);

/**
 * @brief Dispatches encoding adjustments to a targeted uncoding item.
 * @param context Compilation context.
 * @param line Sequential memory index representation.
 * @param extFile Open write mapping handle.
 * @return TRUE if parsing completed smoothly.
 */
BOOL processSingleLabel(CompilationContext *context, int line, FILE *extFile);

/**
 * @brief Constructs missing logical definitions or erases bad files.
 * @param context Compilation context.
 * @param hasError Master Boolean validation checker.
 * @param fileNameile Target identifier mapping string.
 */
void cleanupOrGenerateFiles(CompilationContext *context, BOOL hasError, char* fileNameile);

/**
 * @brief Commits entry labels list logic towards local `.ent` log.
 * @param context Compilation context.
 * @param fileNameile Source target directory baseline mapping.
 */
void generateEntryFile(CompilationContext *context, char* fileNameile);

/**
 * @brief Implements full memory segment outputs compiling into `.ob` format.
 * @param context Compilation context.
 * @param fileNameile Master string context wrapper definition mapping.
 */
void generateObjectFile(CompilationContext *context, char* fileNameile);

#endif
