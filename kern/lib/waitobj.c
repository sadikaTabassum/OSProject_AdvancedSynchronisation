#include <kern/lib/waitobj.h>
#include <kern/lib/spinlock.h>
#include <kern/lib/syscall.h>
#include <kern/thread/PThread/export.h>

struct wait_source_entry {
  uint32_t source;
  uint32_t reg_seq;
  uint32_t ready_seq;
  uint32_t active;
  uint32_t ready;
};

struct wait_object {
  uint32_t used;
  uint32_t owner_pid;
  char wait_cv;
  struct wait_source_entry entries[WAIT_OBJECT_MAX_SOURCES];
};

static spinlock_t waitobj_lk;
static struct wait_object wait_objects[WAIT_OBJECT_MAX];
static uint32_t waitobj_seq;

static int
wait_object_valid_id(unsigned int wait_id)
{
  return 1 <= wait_id && wait_id <= WAIT_OBJECT_MAX;
}

static struct wait_object *
wait_object_get(unsigned int wait_id)
{
  return &wait_objects[wait_id - 1];
}

static int
wait_object_find_slot(struct wait_object *obj, uint32_t source)
{
  unsigned int i;

  for (i = 0; i < WAIT_OBJECT_MAX_SOURCES; i++) {
    if (obj->entries[i].active && obj->entries[i].source == source) {
      return i;
    }
  }

  return -1;
}

static int
wait_object_find_free_slot(struct wait_object *obj)
{
  unsigned int i;

  for (i = 0; i < WAIT_OBJECT_MAX_SOURCES; i++) {
    if (!obj->entries[i].active) {
      return i;
    }
  }

  return -1;
}

static int
wait_object_find_ready_slot(struct wait_object *obj)
{
  int slot;
  unsigned int i;
  uint32_t best_seq;

  slot = -1;
  best_seq = 0xffffffff;

  for (i = 0; i < WAIT_OBJECT_MAX_SOURCES; i++) {
    if (obj->entries[i].active && obj->entries[i].ready &&
        obj->entries[i].ready_seq < best_seq) {
      best_seq = obj->entries[i].ready_seq;
      slot = i;
    }
  }

  return slot;
}

static void
wait_object_clear(struct wait_object *obj)
{
  unsigned int i;

  obj->used = 0;
  obj->owner_pid = NUM_IDS;
  obj->wait_cv = 0;

  for (i = 0; i < WAIT_OBJECT_MAX_SOURCES; i++) {
    obj->entries[i].source = 0;
    obj->entries[i].reg_seq = 0;
    obj->entries[i].ready_seq = 0;
    obj->entries[i].active = 0;
    obj->entries[i].ready = 0;
  }
}

static unsigned int
wait_object_check_owner(unsigned int owner_pid, unsigned int wait_id,
                        struct wait_object **obj_store)
{
  struct wait_object *obj;

  if (!wait_object_valid_id(wait_id)) {
    return E_INVAL_ID;
  }

  obj = wait_object_get(wait_id);
  if (!obj->used) {
    return E_INVAL_ID;
  }

  if (obj->owner_pid != owner_pid) {
    return E_INVAL_PID;
  }

  *obj_store = obj;
  return E_SUCC;
}

void
wait_object_init(void)
{
  unsigned int i;

  spinlock_init(&waitobj_lk);
  waitobj_seq = 1;

  for (i = 0; i < WAIT_OBJECT_MAX; i++) {
    wait_object_clear(&wait_objects[i]);
  }
}

unsigned int
wait_object_create(unsigned int owner_pid, unsigned int *wait_id_store)
{
  unsigned int wait_id;

  spinlock_acquire(&waitobj_lk);

  for (wait_id = 1; wait_id <= WAIT_OBJECT_MAX; wait_id++) {
    struct wait_object *obj = wait_object_get(wait_id);

    if (!obj->used) {
      wait_object_clear(obj);
      obj->used = 1;
      obj->owner_pid = owner_pid;
      *wait_id_store = wait_id;
      spinlock_release(&waitobj_lk);
      return E_SUCC;
    }
  }

  spinlock_release(&waitobj_lk);
  return E_MEM;
}

unsigned int
wait_object_destroy(unsigned int owner_pid, unsigned int wait_id)
{
  struct wait_object *obj;
  unsigned int ret;

  spinlock_acquire(&waitobj_lk);
  ret = wait_object_check_owner(owner_pid, wait_id, &obj);
  if (ret != E_SUCC) {
    spinlock_release(&waitobj_lk);
    return ret;
  }

  wait_object_clear(obj);
  thread_wakeup(&obj->wait_cv);
  spinlock_release(&waitobj_lk);
  return E_SUCC;
}

unsigned int
wait_object_add_source(unsigned int owner_pid, unsigned int wait_id, uint32_t source)
{
  struct wait_object *obj;
  unsigned int ret;
  int slot;

  spinlock_acquire(&waitobj_lk);
  ret = wait_object_check_owner(owner_pid, wait_id, &obj);
  if (ret != E_SUCC) {
    spinlock_release(&waitobj_lk);
    return ret;
  }

  slot = wait_object_find_slot(obj, source);
  if (slot >= 0) {
    spinlock_release(&waitobj_lk);
    return E_SUCC;
  }

  slot = wait_object_find_free_slot(obj);
  if (slot < 0) {
    spinlock_release(&waitobj_lk);
    return E_MEM;
  }

  obj->entries[slot].source = source;
  obj->entries[slot].reg_seq = waitobj_seq++;
  obj->entries[slot].ready_seq = 0;
  obj->entries[slot].active = 1;
  obj->entries[slot].ready = 0;

  spinlock_release(&waitobj_lk);
  return E_SUCC;
}

unsigned int
wait_object_remove_source(unsigned int owner_pid, unsigned int wait_id, uint32_t source)
{
  struct wait_object *obj;
  unsigned int ret;
  int slot;

  spinlock_acquire(&waitobj_lk);
  ret = wait_object_check_owner(owner_pid, wait_id, &obj);
  if (ret != E_SUCC) {
    spinlock_release(&waitobj_lk);
    return ret;
  }

  slot = wait_object_find_slot(obj, source);
  if (slot < 0) {
    spinlock_release(&waitobj_lk);
    return E_INVAL_EVENT;
  }

  obj->entries[slot].source = 0;
  obj->entries[slot].reg_seq = 0;
  obj->entries[slot].ready_seq = 0;
  obj->entries[slot].active = 0;
  obj->entries[slot].ready = 0;

  spinlock_release(&waitobj_lk);
  return E_SUCC;
}

unsigned int
wait_object_wait(unsigned int owner_pid, unsigned int wait_id, uint32_t *source_store)
{
  struct wait_object *obj;
  unsigned int ret;
  unsigned int i;
  int slot;
  int has_source;

  spinlock_acquire(&waitobj_lk);
  ret = wait_object_check_owner(owner_pid, wait_id, &obj);
  if (ret != E_SUCC) {
    spinlock_release(&waitobj_lk);
    return ret;
  }

  has_source = 0;
  for (i = 0; i < WAIT_OBJECT_MAX_SOURCES; i++) {
    if (obj->entries[i].active) {
      has_source = 1;
      break;
    }
  }
  if (!has_source) {
    spinlock_release(&waitobj_lk);
    return E_INVAL_EVENT;
  }

  while (1) {
    slot = wait_object_find_ready_slot(obj);
    if (slot >= 0) {
      *source_store = obj->entries[slot].source;
      obj->entries[slot].source = 0;
      obj->entries[slot].reg_seq = 0;
      obj->entries[slot].ready_seq = 0;
      obj->entries[slot].active = 0;
      obj->entries[slot].ready = 0;
      spinlock_release(&waitobj_lk);
      return E_SUCC;
    }

    thread_sleep(&obj->wait_cv, &waitobj_lk);

    ret = wait_object_check_owner(owner_pid, wait_id, &obj);
    if (ret != E_SUCC) {
      spinlock_release(&waitobj_lk);
      return ret;
    }
  }
}

unsigned int
wait_object_signal(uint32_t source)
{
  unsigned int wait_id;
  int best_wait_id;
  int best_slot;
  uint32_t best_seq;

  best_wait_id = -1;
  best_slot = -1;
  best_seq = 0xffffffff;

  spinlock_acquire(&waitobj_lk);

  for (wait_id = 1; wait_id <= WAIT_OBJECT_MAX; wait_id++) {
    struct wait_object *obj = wait_object_get(wait_id);
    unsigned int i;

    if (!obj->used) {
      continue;
    }

    for (i = 0; i < WAIT_OBJECT_MAX_SOURCES; i++) {
      if (obj->entries[i].active &&
          !obj->entries[i].ready &&
          obj->entries[i].source == source &&
          obj->entries[i].reg_seq < best_seq) {
        best_seq = obj->entries[i].reg_seq;
        best_wait_id = wait_id;
        best_slot = i;
      }
    }
  }

  if (best_wait_id < 0) {
    spinlock_release(&waitobj_lk);
    return E_SUCC;
  }

  wait_object_get(best_wait_id)->entries[best_slot].ready = 1;
  wait_object_get(best_wait_id)->entries[best_slot].ready_seq = waitobj_seq++;
  wait_object_get(best_wait_id)->entries[best_slot].reg_seq = waitobj_seq++;
  thread_wakeup(&wait_object_get(best_wait_id)->wait_cv);

  spinlock_release(&waitobj_lk);
  return E_SUCC;
}
