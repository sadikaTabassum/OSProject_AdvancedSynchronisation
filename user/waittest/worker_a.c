#include <proc.h>
#include <stdio.h>
#include <types.h>
#include <waitobj.h>
#include <waittest.h>

int main(int argc, char **argv)
{
	int wait_id;
	uint32_t source;

	printf("[waittest/A] worker started.\n");

	wait_id = wait_object_create();
	if (wait_id < 0) {
		printf("[waittest/A] failed to create wait object.\n");
		while (1) yield();
	}

	wait_object_add(wait_id, WAITTEST_S1_A);
	printf("[waittest/A] Scenario 1 registered source 0x%x.\n", WAITTEST_S1_A);
	wait_object_wait(wait_id, &source);
	printf("[waittest/A] Scenario 1 woke on source 0x%x.\n", source);

	waittest_settle(32);

	wait_object_add(wait_id, WAITTEST_S3_A);
	wait_object_add(wait_id, WAITTEST_S3_B);
	printf("[waittest/A] Scenario 3 registered sources 0x%x and 0x%x.\n",
	       WAITTEST_S3_A, WAITTEST_S3_B);

	wait_object_wait(wait_id, &source);
	printf("[waittest/A] Scenario 3 first wake on source 0x%x.\n", source);

	wait_object_wait(wait_id, &source);
	printf("[waittest/A] Scenario 3 second wake on source 0x%x.\n", source);
	printf("[waittest/A] worker finished scripted waits.\n");

	while (1) yield();
	return 0;
}
