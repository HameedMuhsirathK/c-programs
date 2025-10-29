// hello_kern.c
#include <linux/bpf.h>
#include <bpf/bpf_helpers.h>

struct {
    __uint(type, BPF_MAP_TYPE_PERF_EVENT_ARRAY);
} output SEC(".maps");

// This is our data structure that we’ll send to user space
struct data_t {
    int pid;
    char message[12];
};

// License required for eBPF programs
char LICENSE[] SEC("license") = "GPL";

// eBPF program section
SEC("tracepoint/syscalls/sys_enter_execve")
int hello_world(struct trace_event_raw_sys_enter *ctx)
{
    struct data_t data = {};
    data.pid = bpf_get_current_pid_tgid() >> 32;
    __builtin_memcpy(data.message, "Hello World", 12);

    // Send to user-space via perf buffer
    bpf_perf_event_output(ctx, &output, BPF_F_CURRENT_CPU, &data, sizeof(data));
    return 0;
}
