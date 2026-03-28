#ifndef _USER_WAITTEST_H_
#define _USER_WAITTEST_H_

#include <gcc.h>
#include <proc.h>
#include <types.h>

#define WAITTEST_S1_A 0x101
#define WAITTEST_S1_B 0x102
#define WAITTEST_S1_C 0x103

#define WAITTEST_S2_A 0x201
#define WAITTEST_S2_B 0x202
#define WAITTEST_S2_C 0x203

#define WAITTEST_S3_A 0x301
#define WAITTEST_S3_B 0x302
#define WAITTEST_S3_E 0x305

static gcc_inline void
waittest_settle(unsigned int rounds)
{
	while (rounds--) {
		yield();
	}
}

#endif /* !_USER_WAITTEST_H_ */
