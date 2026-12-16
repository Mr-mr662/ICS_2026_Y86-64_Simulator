#include "cpu_common.h"

/* 每个阶段通过 CPU 结构体中的暂存值传递数据。请补全以下六个阶段。 */
void fetch(CPU *cpu)
{
    uint64_t byte0 = read_mem(cpu, cpu->pc, 1);
    if (cpu->stat != AOK) return;
    cpu->icode = (int)(byte0 >> 4);
    cpu->ifun = (int)(byte0 & 15);

    /* TODO: 校验指令和寄存器编码，处理 halt，读取寄存器字节和立即数，计算 valP。
       完成实现后删除下面的占位状态。 */
    if (cpu->icode == I_HALT && cpu->ifun == 0) {
        cpu->stat = HLT;
        return;
    }
    if (cpu->icode == I_NOP && cpu->ifun == 0) {
        cpu->stat = AOK;
        cpu->valP = cpu->pc + 1;
        return;
    }
    if(cpu->icode ==I_IRMOVQ && cpu->ifun == 0){
        uint64_t byte1 = read_mem(cpu, cpu->pc + 1, 1);
        if (cpu->stat != AOK) return;
        cpu->rA = (int)(byte1 >> 4);
        cpu->rB = (int)(byte1 & 15);
        if(cpu->rA != RNONE || cpu->rB== RNONE){
            cpu->stat = INS;
            return;
        }
        cpu->valC = read_mem(cpu, cpu->pc + 2, 8);
        if (cpu->stat != AOK) return;
        cpu->valP = cpu->pc + 10;
        cpu->stat = AOK;
        return;
    }
    if (cpu->icode == I_RRMOVQ && cpu->ifun >= 0 && cpu->ifun <= 6) {
        uint64_t byte1 = read_mem(cpu, cpu->pc + 1, 1);
        if (cpu->stat != AOK) return;
        cpu->rA = (int)(byte1 >> 4);
        cpu->rB = (int)(byte1 & 15);
        if(cpu->rA == RNONE || cpu->rB == RNONE){
            cpu->stat = INS;
            return;
        }
        cpu->valP = cpu->pc + 2;
        cpu->stat = AOK;
        return;
    }
    if(cpu->icode == I_RMMOVQ && cpu->ifun == 0) {
        uint64_t byte1 = read_mem(cpu, cpu->pc + 1, 1);
        if (cpu->stat != AOK) return;
        cpu->rA = (int)(byte1 >> 4);
        cpu->rB = (int)(byte1 & 15);
        if(cpu->rA == RNONE || cpu->rB == RNONE){
            cpu->stat = INS;
            return;
        }
        cpu->valC = read_mem(cpu, cpu->pc + 2, 8);
        if (cpu->stat != AOK) return;
        cpu->valP = cpu->pc + 10;
        cpu->stat = AOK;
        return;
    }
    if (cpu->icode == I_MRMOVQ && cpu->ifun == 0) {
        uint64_t byte1 = read_mem(cpu, cpu->pc + 1, 1);
        if (cpu->stat != AOK) return;
        cpu->rA = (int)(byte1 >> 4);
        cpu->rB = (int)(byte1 & 15);
        if(cpu->rA == RNONE || cpu->rB == RNONE){
            cpu->stat = INS;
            return;
        }
        cpu->valC = read_mem(cpu, cpu->pc + 2, 8);
        if (cpu->stat != AOK) return;
        cpu->valP = cpu->pc + 10;
        cpu->stat = AOK;
        return;
    }
    if (cpu->icode == I_ALU && cpu->ifun >= 0 && cpu->ifun <= 3) {
        uint64_t byte1 = read_mem(cpu, cpu->pc + 1, 1);
        if (cpu->stat != AOK) return;
        cpu->rA = (int)(byte1 >> 4);
        cpu->rB = (int)(byte1 & 15);
        if(cpu->rA == RNONE || cpu->rB == RNONE){
            cpu->stat = INS;
            return;
        }
        cpu->valP = cpu->pc + 2;
        cpu->stat = AOK;
        return;
    }
    if (cpu->icode == I_JMP && cpu->ifun >= 0 && cpu->ifun <= 6) {
        cpu->valC = read_mem(cpu, cpu->pc + 1, 8);
        if (cpu->stat != AOK) return;
        cpu->valP = cpu->pc + 9;
        cpu->stat = AOK;
        return;
    }
    if (cpu->icode == I_PUSHQ && cpu->ifun == 0) {
        uint64_t byte1 = read_mem(cpu, cpu->pc + 1, 1);
        if (cpu->stat != AOK) return;
        cpu->rA = (int)(byte1 >> 4);
        cpu->rB = (int)(byte1 & 15);
        if(cpu->rA == RNONE || cpu->rB != RNONE){
            cpu->stat = INS;
            return;
        }
        cpu->valP = cpu->pc + 2;
        cpu->stat = AOK;
        return;
    }
    if (cpu->icode == I_POPQ && cpu->ifun == 0) {
        uint64_t byte1 = read_mem(cpu, cpu->pc + 1, 1);
        if (cpu->stat != AOK) return;
        cpu->rA = (int)(byte1 >> 4);
        cpu->rB = (int)(byte1 & 15);
        if(cpu->rA == RNONE || cpu->rB != RNONE){
            cpu->stat = INS;
            return;
        }
        cpu->valP = cpu->pc + 2;
        cpu->stat = AOK;
        return;
    }  
    if(cpu->icode == I_CALL && cpu->ifun == 0) {
        cpu->valC = read_mem(cpu, cpu->pc + 1, 8);
        if (cpu->stat != AOK) return;
        cpu->valP = cpu->pc + 9;
        cpu->stat = AOK;
        return;
    }
    if(cpu->icode == I_RET && cpu->ifun == 0) {
        cpu->valP = cpu->pc + 1;
        cpu->stat = AOK;
        return;
    }
    

    cpu->stat = INS;
}

void decode(CPU *cpu)
{
    /* TODO: 根据指令选择源寄存器，将读取的值写入 valA 和 valB。
       栈操作隐式使用 RSP，RNONE 对应的值为 0。 */
    if((cpu->icode == I_ALU|| cpu->icode == I_RRMOVQ || cpu->icode == I_RMMOVQ) && cpu->rA != RNONE) {
        cpu->valA = cpu->reg[cpu->rA];
    } else {
        cpu->valA = 0;
    }
    if((cpu->icode == I_ALU || cpu->icode == I_MRMOVQ || cpu->icode == I_RMMOVQ) && cpu->rB != RNONE) {
        cpu->valB = cpu->reg[cpu->rB];
    } else {
        cpu->valB = 0;
    }
    if(cpu ->icode == I_PUSHQ) {
        cpu->valA = cpu->reg[cpu->rA];
    }
    if(cpu->icode == I_POPQ || cpu->icode == I_RET) {
        cpu->valA = cpu->reg[RSP];
    }
    if(cpu->icode == I_PUSHQ || cpu->icode == I_POPQ) {
        cpu->valB = cpu->reg[RSP];
    }
    if(cpu->icode == I_CALL || cpu->icode == I_RET) {
        cpu->valB = cpu->reg[RSP];
    }
    
}

void execute(CPU *cpu)
{
    /* TODO: 选择 ALU 操作数并计算 valE。OPq 更新 ZF、SF、OF。
       条件传送和跳转使用 check_cond 计算 cnd。使用无符号运算实现 64 位回绕。 */
    cpu->valE = 0;
    cpu->cnd = 0;
    if (cpu->icode == I_IRMOVQ && cpu->ifun == 0) {
        cpu->valE = cpu->valC;
    }
    if (cpu->icode == I_ALU) {
        switch (cpu->ifun) {
            case 0: 
                cpu->valE = cpu->valB + cpu->valA;
                break;
            case 1: 
                cpu->valE = cpu->valB - cpu->valA;
                break;
            case 2: 
                cpu->valE = cpu->valB & cpu->valA;
                break;
            case 3: 
                cpu->valE = cpu->valB ^ cpu->valA;
                break;
            default:
                cpu->stat = INS; 
                return;
        }
       
        uint64_t sign_a = cpu->valA >> 63;
        uint64_t sign_b = cpu->valB >> 63;
        uint64_t sign_e = cpu->valE >> 63;

        cpu->zf = (cpu->valE == 0);
        cpu->sf = (sign_e );
        
        if (cpu->ifun == 0) { 
            cpu->of = (sign_a == sign_b && sign_a != sign_e);
        } else if (cpu->ifun == 1) { 
            cpu->of = (sign_a != sign_b && sign_b != sign_e);
        } else {
            cpu->of = 0;        
        }
    }
    if (cpu->icode == I_RRMOVQ) {
        cpu->cnd = check_cond(cpu, cpu->ifun);
        cpu->valE = cpu->valA;

    }
    if(cpu->icode == I_RMMOVQ || cpu->icode == I_MRMOVQ) {
        cpu->valE = cpu->valB + cpu->valC;
    }
    if(cpu->icode == I_JMP) {
        cpu->cnd = check_cond(cpu, cpu->ifun);
    }
    if(cpu->icode == I_CALL || cpu->icode == I_PUSHQ) {
        cpu->valE = cpu->valB - 8;
    }
    if(cpu->icode == I_RET || cpu->icode == I_POPQ) {
        cpu->valE = cpu->valB + 8;
    }
}

void memory_stage(CPU *cpu)
{
    /* TODO: 根据指令访问内存。pushq 写入 valA，call 写入 valP。
       读取操作将结果写入 valM，使用 read_mem 和 write_mem 检查地址。 */
    if(cpu->icode == I_RMMOVQ) {
        write_mem(cpu, cpu->valE, 8, cpu->valA);
    }
    if(cpu->icode == I_MRMOVQ) {
        cpu->valM = read_mem(cpu, cpu->valE, 8);
    }
    if(cpu->icode == I_PUSHQ) {
        write_mem(cpu, cpu->valE, 8, cpu->valA);
    }
    if(cpu->icode == I_POPQ) {
        cpu->valM = read_mem(cpu, cpu->valA, 8);
    }
    if(cpu->icode == I_CALL) {
        write_mem(cpu, cpu->valE, 8, cpu->valP);
    }
    if(cpu->icode == I_RET) {
        cpu->valM = read_mem(cpu, cpu->valA, 8);
    }
}

void write_back(CPU *cpu)
{
    /* TODO: 选择 dstE、dstM 并写入寄存器。
       若两者均为 RSP，valM 应覆盖 valE。 */
    if(cpu->icode == I_IRMOVQ) {
        cpu->reg[cpu->rB] = cpu->valE;
    }
    if(cpu->icode == I_ALU) {
        cpu->reg[cpu->rB] = cpu->valE;
    }
    if(cpu->icode == I_RRMOVQ&& cpu->cnd) {
        cpu->reg[cpu->rB] = cpu->valE;
    }
    if(cpu->icode == I_MRMOVQ) {
        cpu->reg[cpu->rA] = cpu->valM;
    }
    if(cpu->icode == I_CALL || cpu->icode == I_PUSHQ) {
        cpu->reg[RSP] = cpu->valE;
    }
    if(cpu->icode == I_RET || cpu->icode == I_POPQ) {
        cpu->reg[RSP] = cpu->valE;
        if(cpu->icode == I_POPQ) {
            cpu->reg[cpu->rA] = cpu->valM;
        }
    }
}

void update_pc(CPU *cpu)
{
    /* TODO: 按 call、条件跳转、ret 或顺序执行选择下一条指令的地址。 */
    if(cpu->icode == I_JMP && cpu->cnd) {
        cpu->pc = cpu->valC;
    } else {
        cpu->pc = cpu->valP;
    }
    if(cpu->icode == I_CALL) {
        cpu->pc = cpu->valC;
    }
    if(cpu->icode == I_RET) {
        cpu->pc = cpu->valM;
    }
}
