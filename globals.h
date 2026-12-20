#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Array size definitions */
#define FUNCTIONS_ARRAY_SIZE 16
#define MAX_MEMORY_SIZE 4096
#define REGISTER_ARRAY_SIZE 8
#define INITIAL_ARRAY_SIZE 10

/* String size definitions */
#define EXTRA_SPACE 2
#define DOUBLE 2
#define LINE_MAX_LENGTH 80
#define LABEL_MAX_LENGTH 31
#define OPERAND_MAX_LENGTH 77
#define MAX_NUMBER_OF_OPERANDS 2
#define EXTRA_SPACE_FOR_LINE_NUMBER 6
#define MEMORY_FIRST_ADDRESS 100
#define MAX_DATA_PARAMETER_LENGTH (LINE_MAX_LENGTH - 6)
#define MAX_MACROS 100
#define MAX_FILENAME_LEN 100

/* Pre-assembler definitions */
#define MACRO_FATAL_ERROR 0
#define MACRO_SKIP_LINE 1
#define MACRO_DEF_STARTED 2
#define NUMBERED_LINE_EXTRA 20
#define EMPTY_STRING_ALLOC 1
#define INITIAL_LINE_NUMBER 1

/* Return values */
#define SUCCESS 0
#define FAILED_TO_PARSE -1
#define FAILED_TO_OPEN_FILE -2
#define INVALID_LINE_NUMBER -3
#define NOT_ENOUGH_MEMORY -4
#define OPERAND_ADDRESSING_NOT_FOUND -5
#define NOT_A_LABEL -6
#define FAIL -7

/* Bit definitions */
#define FIRST_BIT 1
#define SECOND_BIT 2
#define THIRD_BIT 4
#define FOURTH_BIT 8

#define A_TYPE FIRST_BIT
#define R_TYPE SECOND_BIT
#define E_TYPE THIRD_BIT

#define CODE_ATTRIBUTE FIRST_BIT
#define DATA_ATTRIBUTE SECOND_BIT
#define ENTRY_ATTRIBUTE THIRD_BIT
#define EXTERNAL_ATTRIBUTE FOURTH_BIT

/* Boolean values */
#define BOOL int
#define TRUE 1
#define FALSE 0

#define DATA_MASK 0x0FFF
#define TYPE_MASK 0x000F
#define ADDRESSING_MODE_MASK 0x3
#define TYPE_BIT_OFFSET 12

/* Shift definitions */
#define FUNCTION_OPCODE_SHIFT 8
#define FUNCTION_FUNCT_SHIFT 4
#define OPERAND1_ADDRESSING_MODE_SHIFT 2
#define ARE_SHIFT_A 12
#define ARE_SHIFT_R 13
#define ARE_SHIFT_E 14

/* Opcode and Funct definitions... */
#define OPCODE_MOV 0
#define OPCODE_CMP 1
#define OPCODE_ADD 2
#define OPCODE_SUB 2
#define OPCODE_LEA 4
#define OPCODE_CLR 5
#define OPCODE_NOT 5
#define OPCODE_INC 5
#define OPCODE_DEC 5
#define OPCODE_JMP 9
#define OPCODE_BNE 9
#define OPCODE_JSR 9
#define OPCODE_RED 12
#define OPCODE_PRN 13
#define OPCODE_RTS 14
#define OPCODE_STOP 15

#define FUNCT_NONE 0
#define FUNCT_ADD 10
#define FUNCT_SUB 11
#define FUNCT_CLR 10
#define FUNCT_NOT 11
#define FUNCT_INC 12
#define FUNCT_DEC 13
#define FUNCT_JMP 10
#define FUNCT_BNE 11
#define FUNCT_JSR 12

/* Operands counts */
#define NUM_OPERANDS_0 0
#define NUM_OPERANDS_1 1
#define NUM_OPERANDS_2 2

#define SPACE_SAVER 0
#define FILE_EXT_LEN 5

#define max(a,b) ((a) > (b) ? (a) : (b))

/**
 * @brief Represents an instruction's opcode properties.
 */
typedef struct {
    char* name;             /**< Function name string */
    int funct;              /**< Internal function code */
    int opcode;             /**< Operation code */
    int operands_count;     /**< Required number of operands */
    BOOL allowed_addressing_modes[2][4]; /**< Allowed modes for src/dst */
} Function;

/**
 * @brief Represents a symbol within the symbol table.
 */
typedef struct {
    char *name;             /**< Label identifier */
    short value;            /**< Memory address or explicit value */
    char attributes;        /**< Attribute bitmask (CODE, DATA, ENTRY, EXTERN) */
} Label;

/**
 * @brief Represents an extracted instruction operand.
 */
typedef struct {
    char name[OPERAND_MAX_LENGTH]; /**< Raw operand text */
    int addressingMode;            /**< Detected mode (0-3) */
} Operand;

/**
 * @brief Represents a pre-assembler macro block.
 */
typedef struct Macro {
    char* nameMacro;        /**< Macro identifier name */
    char* textMacro;        /**< Extracted body lines */
    int* lineNumbers;       /**< Original source line mappings */
    int lineCount;          /**< Number of lines in macro body */
} Macro;

/**
 * @brief Master state container for the compilation process.
 */
typedef struct {
    short *instructionWords;    /**< Dynamic array for machine code */
    int IC;                     /**< Instruction Counter */
    int instructionWordsSize;   /**< Current code memory capacity */
    Function functions[FUNCTIONS_ARRAY_SIZE]; /**< Instruction table */
    Label *labels;              /**< Dynamic symbol table array */
    int labelsCount;            /**< Total symbols registered */
    int labelsSize;             /**< Current symbol table capacity */
    short registers[REGISTER_ARRAY_SIZE]; /**< Processor registers */
    short *data;                /**< Dynamic array for data segment */
    int dataCount;              /**< Elements pushed to data segment */
    int DC;                     /**< Data Counter */
    int dataSize;               /**< Current data memory capacity */
    char **macroNames;          /**< Active macro name during pre-assembly */
    int macroNameCount;         /**< Total macros registered */
    char **uncoding;            /**< Unresolved labels for 2nd pass */
    char has_error;             /**< Global compilation error flag */
    int *lineMap;               /**< Maps .am lines to .as lines */
    int lineMapSize;            /**< lineMap capacity */
    int lineMapCount;           /**< Total mapped lines */
} CompilationContext;

#endif
