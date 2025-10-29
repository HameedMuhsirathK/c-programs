#include <linux/bpf.h>

// One instruction: add 5 to register r1
struct bpf_insn prog[] = {
    {
        .code = BPF_ALU64 | BPF_ADD | BPF_K,  // 64-bit ALU add immediate
        .dst_reg = 1,                         // destination: r1
        .src_reg = 0,                         // (not used)
        .off = 0,                             // no jump offset
        .imm = 5                              // add constant 5
    },
    {
        .code = BPF_EXIT_INSN()               // return from program
    }
};
