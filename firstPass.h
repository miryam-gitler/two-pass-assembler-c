#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include "globals.h"

/**
 * @brief Validates and extracts a label definition from the start of a sentence.
 * @param context Compilation context.
 * @param sentence Sentence pointer to evaluate and update.
 * @param lineNumber Source line number.
 * @return Label index in table, or an error code.
 */
int isThereALabel(CompilationContext *context, char **sentence, int lineNumber);

/**
 * @brief Parses the .data directive and pushes numbers to memory.
 * @param context Compilation context.
 * @param sentence Directive parameters.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int handleDataDirective(CompilationContext *context, char* sentence, int lineNumber);

/**
 * @brief Parses the .string directive and pushes characters to memory.
 * @param context Compilation context.
 * @param sentence String parameter.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int handleStringDirective(CompilationContext *context, char* sentence, int lineNumber);

/**
 * @brief Modifies a label's attributes to mark it as an entry.
 * @param context Compilation context.
 * @param sentence Label identifier.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int handleEntryDirective(CompilationContext *context, char* sentence, int lineNumber);

/**
 * @brief Registers a label as external.
 * @param context Compilation context.
 * @param sentence Label identifier.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int handleExternDirective(CompilationContext *context, char* sentence, int lineNumber);

/**
 * @brief Identifies directive type and routes to matching handler.
 * @param context Compilation context.
 * @param sentence Directive line string.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int parseDirectiveSentence(CompilationContext *context, char *sentence, int lineNumber);

/**
 * @brief Evaluates an instruction line and builds memory words.
 * @param context Compilation context.
 * @param sentence Instruction string.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int parseInstructionSentence(CompilationContext *context, char *sentence, int lineNumber);

/**
 * @brief High-level router for processing a single sentence string.
 * @param context Compilation context.
 * @param sentence Complete line string.
 * @param lineNumber Source line number.
 * @return SUCCESS or error code.
 */
int parseSentence(CompilationContext *context, char *sentence, int lineNumber);

/**
 * @brief Reads lines from .am file and initiates parsing operations.
 * @param context Compilation context.
 * @param file1 .am source file stream.
 * @return SUCCESS or error code.
 */
int executeSentencesFromFile(CompilationContext *context, FILE *file1);

/**
 * @brief Initiates and finalizes the entire first pass routine.
 * @param context Compilation context.
 * @param file1 Input .am file stream.
 * @return Process execution status.
 */
int firstPass(CompilationContext *context, FILE *file1);

#endif
