#ifndef _USER_WAITOBJ_H_
#define _USER_WAITOBJ_H_

#include <syscall.h>

static gcc_inline int
wait_object_create(void)
{
	return sys_waitobj_create();
}

static gcc_inline int
wait_object_destroy(int wait_id)
{
	return sys_waitobj_destroy(wait_id);
}

static gcc_inline int
wait_object_add(int wait_id, uint32_t source)
{
	return sys_waitobj_add(wait_id, source);
}

static gcc_inline int
wait_object_remove(int wait_id, uint32_t source)
{
	return sys_waitobj_remove(wait_id, source);
}

static gcc_inline int
wait_object_wait(int wait_id, uint32_t *source)
{
	int ret;

	ret = sys_waitobj_wait(wait_id);
	if (ret < 0) {
		return -1;
	}

	if (source != 0) {
		*source = ret;
	}

	return 0;
}

static gcc_inline int
wait_object_signal(uint32_t source)
{
	return sys_waitobj_signal(source);
}

#define wait_object_register_source wait_object_add
#define wait_object_unregister_source wait_object_remove
#define wait_object_notify_source wait_object_signal

#endif /* !_USER_WAITOBJ_H_ */
