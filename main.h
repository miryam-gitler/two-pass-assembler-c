#ifndef MAIN_H  
#define MAIN_H

#include "globals.h"

/**
 * @brief Main execution entry point.
 * @param argc Argument count.
 * @param argv Arguments vector.
 * @return Execution status.
 */
int main(int argc, char *argv[]);

/**
 * @brief Complete pipeline execution for a single target file.
 * @param baseName Target file base name.
 * @return SUCCESS on success, FAILED_TO_PARSE on failure, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int processSingleFile(char *baseName);

/**
 * @brief Orchestrates the macro expansion pre-assembler phase.
 * @param as_fileName Source filename.
 * @param am_fileName Output macro-expanded filename.
 * @param context Compilation context.
 * @return SUCCESS on success, FAILED_TO_PARSE on failure, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int runPreAssembler(char *as_fileName, char *am_fileName, CompilationContext *context);

/**
 * @brief Orchestrates the first pass (symbol discovery & memory allocation).
 * @param am_fileName Expanded source filename.
 * @param context Compilation context.
 * @param baseName Original base filename for error reporting.
 * @return SUCCESS on success, FAILED_TO_PARSE on failure, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int runFirstPass(char *am_fileName, CompilationContext *context, char *baseName);

/**
 * @brief Orchestrates the second pass (address resolution & file generation).
 * @param baseName Original base filename.
 * @param context Compilation context.
 */
void runSecondPass(char *baseName, CompilationContext *context);

/**
 * @brief Helper to populate a Function struct with given properties.
    * @param f Function struct pointer to populate.
    * @param name Function name string.
    * @param opcode Opcode numeric value.
    * @param funct Function code numeric value.
    * @param operands_count Number of operands (0, 1, or 2).
    * @param src0-3 Allowed addressing modes for source operand (if applicable).
    * @param dst0-3 Allowed addressing modes for destination operand (if applicable).
    * @return void.
 */
void setFunction(Function *f, char *name, int opcode, int funct, int operands_count, 
                 BOOL src0, BOOL src1, BOOL src2, BOOL src3, 
                 BOOL dst0, BOOL dst1, BOOL dst2, BOOL dst3);

/**
 * @brief Populates the instruction set function table.
 * @param context Compilation context.
 */
void functionsInitialization(CompilationContext *context);

/**
 * @brief Allocates initial memory arrays and resets context flags.
 * @param context Compilation context.
 * @return SUCCESS on success, NOT_ENOUGH_MEMORY on memory allocation failure.
 */
int contextInitialization(CompilationContext *context);

/**
 * @brief Frees all dynamic memory within the context safely.
 * @param context Compilation context.
 */
void freeMemory(CompilationContext *context);

#endif
