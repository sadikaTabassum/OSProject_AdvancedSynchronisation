#ifndef _KERN_TRAP_TSYSCALL_H_
#define _KERN_TRAP_TSYSCALL_H_

#ifdef _KERN_

unsigned int get_curid(void);
unsigned int syscall_get_arg1(tf_t *tf);
unsigned int syscall_get_arg2(tf_t *tf);
unsigned int syscall_get_arg3(tf_t *tf);
unsigned int syscall_get_arg4(tf_t *tf);
unsigned int syscall_get_arg5(tf_t *tf);
unsigned int syscall_get_arg6(tf_t *tf);

void syscall_set_errno(tf_t *tf, unsigned int errno);
void syscall_set_retval1(tf_t *tf, unsigned int retval);
void syscall_set_retval2(tf_t *tf, unsigned int retval);
void syscall_set_retval3(tf_t *tf, unsigned int retval);
void syscall_set_retval4(tf_t *tf, unsigned int retval);
void syscall_set_retval5(tf_t *tf, unsigned int retval);

unsigned int container_can_consume(unsigned int curid, unsigned int quota);
unsigned int container_get_nchildren(unsigned int curid);
unsigned int proc_create(void *elf_addr, unsigned int);
void thread_yield(void);
unsigned int wait_object_create(unsigned int owner_pid, unsigned int *wait_id_store);
unsigned int wait_object_destroy(unsigned int owner_pid, unsigned int wait_id);
unsigned int wait_object_add_source(unsigned int owner_pid, unsigned int wait_id, uint32_t source);
unsigned int wait_object_remove_source(unsigned int owner_pid, unsigned int wait_id, uint32_t source);
unsigned int wait_object_wait(unsigned int owner_pid, unsigned int wait_id, uint32_t *source_store);
unsigned int wait_object_signal(uint32_t source);

#endif /* _KERN_ */

#endif /* !_KERN_TRAP_TSYSCALL_H_ */
