#include <stdio.h>
#include <string.h>
#include "sap1.h"

void sap1_reset(sap1_t *cpu) {
    memset(cpu, 0, sizeof(*cpu));
}

void sap1_load(sap1_t *cpu, const uint8_t *words, size_t count) {
    for (size_t i = 0; i < count && i < SAP1_MEM_SIZE; i++)
        cpu->mem[i] = words[i];
}

const char *sap1_mnemonic(sap1_op_t op) {
    switch (op) {
    case SAP1_NOP: return "NOP";
    case SAP1_LDA: return "LDA";
    case SAP1_STA: return "STA";
    case SAP1_ADD: return "ADD";
    case SAP1_SUB: return "SUB";
    case SAP1_JMP: return "JMP";
    case SAP1_JZ:  return "JZ";
    case SAP1_OUT: return "OUT";
    case SAP1_HLT: return "HLT";
    default:       return "???";
    }
}

void sap1_run(sap1_t *cpu, int max_steps, int trace) {
    for (int step = 0; step < max_steps && !cpu->halted && !cpu->fault; step++) {
        /* FETCH "magico": in step0 leggiamo la parola intera in un colpo e
         * spacchettiamo i nibble. Nessun MAR, nessun IR. In step1 questo
         * diventa: T1 PC->MAR ; T2 mem[MAR]->IR, PC++ ; T3 IR.operando->MAR. */
        uint8_t word    = cpu->mem[cpu->pc & 0x0F];
        sap1_op_t op    = (sap1_op_t)(word >> 4);
        uint8_t operand = word & 0x0F;
        uint8_t next_pc = (cpu->pc + 1) & 0x0F;

        if (trace)
            printf("  pc=%2u  %-3s %-2u   | acc=%2u out=%2u\n",
                   cpu->pc, sap1_mnemonic(op), operand, cpu->acc, cpu->out);

        switch (op) {
        case SAP1_NOP:
            break;

        case SAP1_LDA:
            /* ACC = mem[operand]. Un solo trasferimento, l'operando e' un
             * indirizzo che pilota direttamente la memoria: qui la bugia del
             * fetch magico non si vede ancora. */
            cpu->acc = cpu->mem[operand] & 0x0F;
            break;

        case SAP1_OUT:
            cpu->out = cpu->acc;
            break;

        case SAP1_HLT:
            cpu->halted = 1;
            break;

        case SAP1_ADD:
        case SAP1_SUB:
            /* IL MURO. ADD vuole ACC e mem[operand] dentro l'ALU nello stesso
             * istante. ACC ce l'hai in un registro. L'uscita della memoria e'
             * transitoria e l'adder e' combinatorio: senza un secondo registro
             * che tenga fermo l'operando, la somma non ha due ingressi stabili
             * da cui partire. */
            cpu->fault =
                "ADD/SUB richiede ACC e un secondo operando nell'ALU "
                "contemporaneamente.\n"
                "             ACC ce l'hai; il secondo no. Serve il registro B "
                "-> vai a step2.\n"
                "             (e prima ancora servono MAR/IR per un fetch "
                "onesto -> step1)";
            break;

        case SAP1_STA:
        case SAP1_JMP:
        case SAP1_JZ:
            cpu->fault =
                "istruzione non ancora implementata a step0 "
                "(STA/JMP: step1, JZ: step3). Vedi docs/sap1.md.";
            break;

        default:
            cpu->fault = "opcode sconosciuto";
            break;
        }

        /* su fault, lascia il PC sull'istruzione colpevole (non su quella dopo) */
        if (!cpu->fault)
            cpu->pc = next_pc;
    }
}
