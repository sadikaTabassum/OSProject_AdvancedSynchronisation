#ifndef _KERN_LIB_WAITOBJ_H_
#define _KERN_LIB_WAITOBJ_H_

#ifdef _KERN_

#include <kern/lib/types.h>
#include <kern/lib/x86.h>

#define WAIT_OBJECT_MAX NUM_IDS
#define WAIT_OBJECT_MAX_SOURCES 32

void wait_object_init(void);

unsigned int wait_object_create(unsigned int owner_pid, unsigned int *wait_id_store);
unsigned int wait_object_destroy(unsigned int owner_pid, unsigned int wait_id);
unsigned int wait_object_add_source(unsigned int owner_pid, unsigned int wait_id, uint32_t source);
unsigned int wait_object_remove_source(unsigned int owner_pid, unsigned int wait_id, uint32_t source);
unsigned int wait_object_wait(unsigned int owner_pid, unsigned int wait_id, uint32_t *source_store);
unsigned int wait_object_signal(uint32_t source);

#define wait_object_register_source wait_object_add_source
#define wait_object_unregister_source wait_object_remove_source
#define wait_object_notify_source wait_object_signal

#endif /* _KERN_ */

#endif /* !_KERN_LIB_WAITOBJ_H_ */
