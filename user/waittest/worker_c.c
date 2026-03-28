#include <proc.h>
#include <stdio.h>
#include <types.h>
#include <waitobj.h>
#include <waittest.h>

int main(int argc, char **argv)
{
	int wait_id;
	uint32_t source;

	printf("[waittest/C] worker started.\n");

	wait_id = wait_object_create();
	if (wait_id < 0) {
		printf("[waittest/C] failed to create wait object.\n");
		while (1) yield();
	}

	wait_object_add(wait_id, WAITTEST_S1_C);
	printf("[waittest/C] Scenario 1 registered source 0x%x.\n", WAITTEST_S1_C);
	wait_object_wait(wait_id, &source);
	printf("[waittest/C] Scenario 1 woke on source 0x%x.\n", source);

	waittest_settle(32);

	wait_object_add(wait_id, WAITTEST_S3_A);
	wait_object_add(wait_id, WAITTEST_S3_E);
	printf("[waittest/C] Scenario 3 registered sources 0x%x and 0x%x.\n",
	       WAITTEST_S3_A, WAITTEST_S3_E);

	wait_object_wait(wait_id, &source);
	printf("[waittest/C] Scenario 3 wake on source 0x%x.\n", source);
	printf("[waittest/C] worker finished scripted waits.\n");

	while (1) yield();
	return 0;
}
