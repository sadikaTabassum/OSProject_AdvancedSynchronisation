#include <proc.h>
#include <stdio.h>
#include <types.h>
#include <waitobj.h>
#include <waittest.h>

int main(int argc, char **argv)
{
	int wait_id;
	uint32_t source;
	unsigned int round;

	printf("[waittest/B] worker started.\n");

	wait_id = wait_object_create();
	if (wait_id < 0) {
		printf("[waittest/B] failed to create wait object.\n");
		while (1) yield();
	}

	wait_object_add(wait_id, WAITTEST_S1_B);
	printf("[waittest/B] Scenario 1 registered source 0x%x.\n", WAITTEST_S1_B);
	wait_object_wait(wait_id, &source);
	printf("[waittest/B] Scenario 1 woke on source 0x%x.\n", source);

	waittest_settle(32);

	wait_object_add(wait_id, WAITTEST_S2_A);
	wait_object_add(wait_id, WAITTEST_S2_B);
	wait_object_add(wait_id, WAITTEST_S2_C);
	printf("[waittest/B] Scenario 2 registered sources 0x%x, 0x%x, 0x%x.\n",
	       WAITTEST_S2_A, WAITTEST_S2_B, WAITTEST_S2_C);

	for (round = 0; round < 3; round++) {
		wait_object_wait(wait_id, &source);
		printf("[waittest/B] Scenario 2 wake %d on source 0x%x.\n",
		       round + 1, source);
	}

	printf("[waittest/B] worker finished scripted waits.\n");
	while (1) yield();
	return 0;
}
