//
// Created by CJ on 6/17/26.
//
// Emulator of a VR4300 CPU, a MIPS III ISA CPU

#ifndef SLEN64_CPU_H
#define SLEN64_CPU_H

#include <stdint.h>

#define F_CPU 93750000 // 93.75 MHz
#define INSTRUCTION_CACHE_SIZE 16384
#define DATA_CACHE_SIZE 8192

#define NUM_REGISTERS 32

typedef uint32_t m_instruction_t; // 32-bit wide instructions
typedef uint64_t m_register_t;    // 64-bit wide registers
typedef double m_fp_register_t;   // Whatever the fuck

/**
 * Coprocessor 0
 */
typedef struct {
    uint64_t registers[NUM_REGISTERS];
} cop0;

/**
 * Coprocessor 1, deals with floating point stuff
 */
typedef struct {
    uint64_t registers[16];
} cop1;

/**
 * Struct containing all CPU components
 */
typedef struct {
    m_register_t pc;   // Current instruction addr
    m_register_t next; // Next instruction addr
    m_register_t sp;
    m_register_t hi;
    m_register_t lo;

    m_register_t registers[NUM_REGISTERS];

    // TODO: Implement these coprocessors
    cop0 cop0;
    cop1 cop1;

    uint8_t* instruction_cache;
    uint8_t* data_cache;

    m_instruction_t* rom;
} cpu_t;

enum EXCEPTION {
    HELLO
};

/**
 * Initializes and clears CPU data
 * @return Pointer to CPU object
 */
cpu_t* cpu_init();

/**
 * Executes an instruction and updates registers accordingly
 * @param cpu CPU to update and execute on
 * @param instruction 32-bit instruction word
 */
inline void execute(cpu_t* cpu, const m_instruction_t* instruction);

uint8_t* loadROM();

inline m_instruction_t fetch(const cpu_t* cpu);

/**
 * Returns opcode of given instruction
 * @param instruction Instruction to retrieve opcode from
 * @return Opcode of given instruction
 */
inline uint8_t opcode(const m_instruction_t* instruction);
/**
 * Returns source register index of given instruction
 * Modification of the returned value will NOT modify the value within the register.
 * @param instruction Instruction to retrieve source register from
 * @return Source register index of given instruciton
 */
inline uint8_t rs(const m_instruction_t* instruction);
/**
 * Returns target register index of given instruction.
 * Modification of the returned value will NOT modify the value within the register.
 * @param instruction Instruction to retrieve target register from
 * @return Target register index of given instruciton
 */
inline uint8_t rt(const m_instruction_t* instruction);
/**
 * Returns destination register index of given instruction
 * Modification of the returned value will NOT modify the value within the register.
 * @param instruction Instruction to retrieve destination register from
 * @return Destination register index of given instruciton
 */
inline uint8_t rd(const m_instruction_t* instruction);
/**
 * Returns shift amount of given instruction
 * @param instruction Instruction to retrieve shift amount from
 * @return Shift amount of given instruciton
 */
inline uint8_t shamt(const m_instruction_t* instruction);
/**
 * Returns function code of given instruction
 * @param instruction Instruction to retrieve function code from
 * @return Function code of given instruction
 */
inline uint8_t funct(const m_instruction_t* instruction);
/**
 * Returns 16-bit immediate value of given instruction
 * @param instruction Instruction to retrieve immediate value from
 * @return 16-bit immediate value of given instruction
 */
inline uint16_t imm(const m_instruction_t* instruction);
/**
 * Returns offset value of given instruction.
 * This is functionally the same as imm(), but is renamed to make intent more clear
 * @param instruction Instruction to retrieve offset value from
 * @return Offset value of given instruction
 */
inline uint16_t off(const m_instruction_t* instruction);

/**
 * Returns a pointer to a given register within a given cpu.
 * When dereferenced, this allows you to modify the value within a register itself.
 * @param cpu CPU to retrieve register from
 * @param reg_idx Register index to retrieve pointer of
 * @return Pointer to a given register
 */
inline m_register_t* reg(cpu_t* cpu, uint8_t reg_idx);

/*
 * CPU INSTRUCTIONS =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
 * TODO: Handle overflows
 * TODO: Verify correctness of delay slot logic (BEQ)
 * TODO: Fix SUB and SUBU as (INT32_MIN - 1) is undefined behavior. Same with double-word operations
 */

// ALU Immediate Instructions =-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

/**
 * Performs signed addition on rs and immediate value and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction addi instruction to execute
 */
inline void addi(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs unsigned addition on rs and immediate value and stores the result in rt
 * @param cpu CPU to execute instruction on
 * @param instruction addiu instruction to execute
 */
inline void addiu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Compares signed rs < immediate, if true, then sets rd to 1. Otherwise sets rt to 0
 * @param cpu CPU to execute instruction on
 * @param instruction slti instruction to execute
 */
void slti(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Compares unsigned rs < immediate, if true, then sets rd to 1. Otherwise sets rt to 0
 * @param cpu CPU to execute instruction on
 * @param instruction sltiu instruction to execute
 */
inline void sltiu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs a bitwise AND operation on rs and immediate value and stores the result in rt
 * @param cpu CPU to execute instruction on
 * @param instruction andi instruction to execute
 */
inline void andi(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs a bitwise OR operation on rs and immediate value and stores the result in rt
 * @param cpu CPU to execute instruction on
 * @param instruction ori instruction to execute
 */
inline void ori(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs a bitwise XOR operation on rs and immediate value and stores the result in rt
 * @param cpu CPU to execute instruction on
 * @param instruction xori instruction to execute
 */
inline void xori(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Sign-extends the 16-bit immediate to 64 bits, and adds it to register rs. Stores the 64-bit result to register rt
 * @param cpu CPU to execute instruction on
 * @param instruction daddi instruction to execute
 */
inline void daddi(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Sign-extends the 16-bit immediate to 64 bits, and adds it to register rs. Stores the 64-bit result to register rt
 * @param cpu CPU to execute instruction on
 * @param instruction daddiu instruction to execute
 */
inline void daddiu(cpu_t* cpu, const m_instruction_t* instruction);

// ALU Three-operand Type Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

/**
 * Performs signed addition on rs and rt and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction add instruction to execute
 */
inline void add(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs unsigned addition on rs and rt and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction addu instruction to execute
 */
inline void addu(cpu_t* cpu, const m_instruction_t* instruction);

/**
 * Performs signed subtraction on rs and rt (rt - rs) and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction sub instruction to execute
 */
inline void sub(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs unsigned subtraction on rs and rt (rt - rs) and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction subu instruction to execute
 */
inline void subu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Compares signed rs < rt, if true, then sets rd to 1. Otherwise sets rd to 0
 * @param cpu CPU to execute instruction on
 * @param instruction slt instruction to execute
 */
inline void slt(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Compares unsigned rs < rt, if true, then sets rd to 1. Otherwise sets rd to 0
 * @param cpu CPU to execute instruction on
 * @param instruction sltu instruction to execute
 */
inline void sltu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs a bitwise AND operation on rs and rt and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction and instruction to execute
 */
inline void and(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs a bitwise OR operation on rs and rt and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction or instruction to execute
 */
inline void or(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs a bitwise XOR operation on rs and rt and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction xor instruction to execute
 */
inline void xor(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs a bitwise NOR operation on rs and rt and stores the result in rd
 * @param cpu CPU to execute instruction on
 * @param instruction nor instruction to execute
 */
inline void nor(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Adds the contents of registers rs and rt, and stores the 64-bit result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dadd instruction to execute
 */
inline void dadd(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Adds the unsigned contents of registers rs and rt, and stores the 64-bit unsigned result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction daddu instruction to execute
 */
inline void daddu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Subtracts the contents of register rt from register rs (rt - rs), and stores the 64-bit result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsub instruction to execute
 */
inline void dsub(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Subtracts the unsigned contents of register rt from register rs (rt - rs), and stores the unsigned 64-bit result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsubu instruction to execute
 */
inline void dsubu(cpu_t* cpu, const m_instruction_t* instruction);

// Shift Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-

/**
 * Shifts the contents of register rt sa bits to the left, and inserts 0 to the low-order bits.
 * @param cpu CPU to execute instruction on
 * @param instruction sll instruction to execute
 */
inline void sll(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt sa bits to the right, and inserts 0 to the high-order bits.
 * @param cpu CPU to execute instruction on
 * @param instruction srl instruction to execute
 */
inline void srl(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt sa bits to the right, and sign-extends the high-order bits.
 * @param cpu CPU to execute instruction on
 * @param instruction sra instruction to execute
 */
inline void sra(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt to the left and inserts 0 to the low-order bits.
 * The number of bits by which the register contents are to be shifted is specified by the low-order 5 bits of register rs.
 * @param cpu CPU to execute instruction on
 * @param instruction sllv instruction to execute
 */
inline void sllv(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt to the right and inserts 0 to the high-order bits.
 * The number of bits by which the register contents are to be shifted is specified by the low-order 5 bits of register rs.
 * @param cpu CPU to execute instruction on
 * @param instruction srlv instruction to execute
 */
inline void srlv(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt to the right and sign-extends the high-order bits.
 * The number of bits by which the register contents are to be shifted is specified by the low-order 5 bits of register rs.
 * @param cpu CPU to execute instruction on
 * @param instruction srav instruction to execute
 */
inline void srav(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt sa bits to the left, and inserts 0 to the low-order bits.
 * Stores the 64-bit result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsll instruction to execute
 */
inline void dsll(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt sa bits to the right, and inserts 0 to the high-order bits.
 * Stores the 64-bit result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsrl instruction to execute
 */
inline void dsrl(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt sa bits to the right, and sign-extends the high-order bits.
 * Stores the 64-bit result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsra instruction to execute
 */
inline void dsra(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt to the left, and inserts 0 to the low-order bits.
 * The number of bits by which the register contents are to be shifted is specified by the low-order 6 bits of register rs.
 * Stores the 64-bit result and stores it to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsllv instruction to execute
 */
inline void dsllv(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt to the right, and inserts 0 to the high-order bits.
 * The number of bits by which the register contents are to be shifted is specified by the low-order 6 bits of register rs.
 * Stores the 64-bit result and stores it to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dslrv instruction to execute
 */
inline void dsrlv(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt to the right, and sign-extends the high-order bits.
 * The number of bits by which the register contents are to be shifted is specified by the low-order 6 bits of register rs.
 * Sign-extends the 64-bit result and stores it to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsrav instruction to execute
 */
inline void dsrav(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt 32+sa bits to the left, and inserts 0 to the low-order bits.
 * Stores the 64-bit result to register rd
 * @param cpu CPU to execute instruction on
 * @param instruction dsll32 instruction to execute
 */
inline void dsll32(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt 32+sa bits to the right, and inserts 0 to the high-order bits.
 * Stores the 64-bit result to register rd
 * @param cpu CPU to execute instruction on
 * @param instruction dsrl32 instruction to execute
 */
inline void dsrl32(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Shifts the contents of register rt 32+sa bits to the right, and sign-extends the high-order bits.
 * Stores the 64-bit result to register rd.
 * @param cpu CPU to execute instruction on
 * @param instruction dsra32 instruction to execute
 */
inline void dsra32(cpu_t* cpu, const m_instruction_t* instruction);

// Multiply/Divide Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-

/**
 * Performs signed multiplication on the rs and rt and stores the result in LO and HI registers
 * @param cpu CPU to execute instruction on
 * @param instruction mult instruction to execute
 */
inline void mult(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Performs unsigned multiplication on the rs and rt and stores the result in LO and HI registers
 * @param cpu CPU to execute instruction on
 * @param instruction multu instruction to execute
 */
inline void multu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Divides the contents of register rs by the contents of register rt.
 * The operand is treated as a 32-bit signed integer.
 * Sign-extends (in the 64-bit mode) and stores the 32-bit quotient to special register LO and the 32-bit remainder to special register HI.
 * @param cpu CPU to execute instruction on
 * @param instruction div instruction to execute
 */
void div_s(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Divides the contents of register rs by the contents of register rt.
 * The operand is treated as a 32-bit unsigned integer.
 * Sign-extends (in the 64-bit mode) and stores the 32-bit quotient to special register LO and the 32-bit remainder to special register HI.
 * @param cpu CPU to execute instruction on
 * @param instruction divu instruction to execute
 */
void divu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Moves the value from the given CPU high register to rd
 * @param cpu CPU to execute instruction on
 * @param instruction mfhi instruction to execute
 */
void mfhi(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Moves the value from the given CPU low register to rd
 * @param cpu CPU to execute instruction on
 * @param instruction mflo instruction to execute
 */
void mflo(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Moves the value from rs to the CPU high register
 * @param cpu CPU to execute instruction on
 * @param instruction mthi instruction to execute
 */
void mthi(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Moves the value from rs to the CPU low register
 * @param cpu CPU to execute instruction on
 * @param instruction mtlo instruction to execute
 */
void mtlo(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Multiplies the contents of register rs by the contents of register rt as a signed integer.
 * Stores the 128-bit result to special registers HI and LO
 * @param cpu CPU to execute instruction on
 * @param instruction dmult instruction to execute
 */
void dmult(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Multiplies the contents of register rs by the contents of register rt as an unsigned integer.
 * Stores the 128-bit result to special registers HI and LO.
 * @param cpu CPU to execute instruction on
 * @param instruction dmultu instruction to execute
 */
void dmultu(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Divides the contents of register rs by the contents of register rt.
 * The operand is treated as a signed integer.
 * Stores the 64-bit quotient to special register LO, and the 64-bit remainder to special register HI.
 * @param cpu CPU to execute instruction on
 * @param instruction ddiv instruction to execute
 */
void ddiv(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Divides the contents of register rs by the contents of register rt.
 * The operand is treated as an unsigned integer.
 * Stores the 64-bit quotient to special register LO, and the 64-bit remainder to special register HI.
 * @param cpu CPU to execute instruction on
 * @param instruction ddivu instruction to execute
 */
void ddivu(cpu_t* cpu, const m_instruction_t* instruction);


void j(cpu_t* cpu, const m_instruction_t* instruction);

/**
 * Branches to an offset specified within the instruction and executes the delay slot instruction (instruction after beq)
 * @param cpu CPU to execute instruction on
 * @param instruction beq instruction to execute
 * @return True if executed, false if not
 */
inline uint8_t beq(cpu_t* cpu, const m_instruction_t* instruction);
/**
 * Branches to an offset specified within the instruction and executes the delay slot instruction (instruction after beq).
 * Ignores delay slot instruction if false
 * @param cpu CPU to execute instruction on
 * @param instruction beq instruction to execute
 * @return True if executed, false if not
 */
inline uint8_t beql(cpu_t* cpu, const m_instruction_t* instruction);

// HELPERS =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

m_instruction_t create_instruction
(uint32_t op, uint32_t rs, uint32_t rt, uint32_t rd, uint32_t shamt, uint32_t imm, uint32_t funct);

static inline uint64_t signextend(uint32_t val);

// QOL DEFINES =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

#define NONE 0xFFFFFFFF

enum INSTRUCTION {

    ADDI,
    ADDIU,
    SLTI,
    SLTIU,
    ANDI,
    ORI,
    XORI,
    DADDI,
    DADDIU,

    ADD,
    ADDU,
    SUB,
    SUBU,
    SLT,
    SLTU,
    AND,
    OR,
    XOR,
    NOR,
    DADD,
    DADDU,
    DSUB,
    DSUBU,

    SLL,
    SRL,
    SRA,
    SLLV,
    SRLV,
    SRAV,
    DSLL,
    DSRL,
    DSRA,
    DSLLV,
    DSRLV,
    DSRAV,
    DSLL32,
    DSRL32,
    DSRA32,

    MULT,
    MULTU,
    DIV,
    DIVU,
    MFHI,
    MFLO,
    MTHI,
    MTLO,
    DMULT,
    DMULTU,
    DDIV,
};

// OPCODES =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#define ALU_OPCODE    0b000000

#define ADDI_OPCODE   0b001000
#define ADDIU_OPCODE  0b001001
#define SLTI_OPCODE   0b001010
#define SLTIU_OPCODE  0b001011
#define ANDI_OPCODE   0b001100
#define ORI_OPCODE    0b001101
#define XORI_OPCODE   0b001110
#define DADDI_OPCODE  0b011000
#define DADDIU_OPCODE 0b011001

#define BEQ_OPCODE    0b000100
#define BEQL_OPCODE   0b000101

// FUNCT CODES =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#define ADD_FUNCT    0b100000
#define ADDU_FUNCT   0b100001
#define SUB_FUNCT    0b100010
#define SUBU_FUNCT   0b100011
#define SLT_FUNCT    0b101010
#define SLTU_FUNCT   0b101011
#define AND_FUNCT    0b100100
#define OR_FUNCT     0b100101
#define XOR_FUNCT    0b100110
#define NOR_FUNCT    0b100111
#define DADD_FUNCT   0b101100
#define DADDU_FUNCT  0b101101
#define DSUB_FUNCT   0b101110
#define DSUBU_FUNCT  0b101111

#define SLL_FUNCT    0b000000
#define SRL_FUNCT    0b000010
#define SRA_FUNCT    0b000011
#define SLLV_FUNCT   0b000100
#define SRLV_FUNCT   0b000110
#define SRAV_FUNCT   0b000111
#define DSLL_FUNCT   0b111000
#define DSRL_FUNCT   0b111010
#define DSRA_FUNCT   0b111011
#define DSLLV_FUNCT  0b010100
#define DSRLV_FUNCT  0b010110
#define DSRAV_FUNCT  0b010111
#define DSLL32_FUNCT 0b111100
#define DSRL32_FUNCT 0b111110
#define DSRA32_FUNCT 0b111111

#define MULT_FUNCT   0b011000
#define MULTU_FUNCT  0b011001
#define DIV_FUNCT    0b011010
#define DIVU_FUNCT   0b011011
#define MFHI_FUNCT   0b010000
#define MFLO_FUNCT   0b010010
#define MTHI_FUNCT   0b010001
#define MTLO_FUNCT   0b010011
#define DMULT_FUNCT  0b011100
#define DMULTU_FUNCT 0b011101
#define DDIV_FUNCT   0b011110
#define DDIVU_FUNCT  0b011111

// REGISTER NAMES =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// Assumes a variable named CPU is within scope
#define R0  cpu->registers[0]
#define R1  cpu->registers[1]
#define R2  cpu->registers[2]
#define R3  cpu->registers[3]
#define R4  cpu->registers[4]
#define R5  cpu->registers[5]
#define R6  cpu->registers[6]
#define R7  cpu->registers[7]
#define R8  cpu->registers[8]
#define R9  cpu->registers[9]
#define R10 cpu->registers[10]
#define R11 cpu->registers[11]
#define R12 cpu->registers[12]
#define R13 cpu->registers[13]
#define R14 cpu->registers[14]
#define R15 cpu->registers[15]
#define R16 cpu->registers[16]
#define R17 cpu->registers[17]
#define R18 cpu->registers[18]
#define R19 cpu->registers[19]
#define R20 cpu->registers[20]
#define R21 cpu->registers[21]
#define R22 cpu->registers[22]
#define R23 cpu->registers[23]
#define R24 cpu->registers[24]
#define R25 cpu->registers[25]
#define R26 cpu->registers[26]
#define R27 cpu->registers[27]
#define R28 cpu->registers[28]
#define R29 cpu->registers[29]
#define R30 cpu->registers[30]
#define R31 cpu->registers[31]

#endif //SLEN64_CPU_H