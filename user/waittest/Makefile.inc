# -*-Makefile-*-

OBJDIRS		+= $(USER_OBJDIR)/waittest

USER_WAITTEST_A_SRC	+= $(USER_DIR)/waittest/worker_a.c
USER_WAITTEST_A_OBJ	:= $(patsubst %.c, $(OBJDIR)/%.o, $(USER_WAITTEST_A_SRC))
KERN_BINFILES		+= $(USER_OBJDIR)/waittest/worker_a

USER_WAITTEST_B_SRC	+= $(USER_DIR)/waittest/worker_b.c
USER_WAITTEST_B_OBJ	:= $(patsubst %.c, $(OBJDIR)/%.o, $(USER_WAITTEST_B_SRC))
KERN_BINFILES		+= $(USER_OBJDIR)/waittest/worker_b

USER_WAITTEST_C_SRC	+= $(USER_DIR)/waittest/worker_c.c
USER_WAITTEST_C_OBJ	:= $(patsubst %.c, $(OBJDIR)/%.o, $(USER_WAITTEST_C_SRC))
KERN_BINFILES		+= $(USER_OBJDIR)/waittest/worker_c

waittest: $(USER_OBJDIR)/waittest/worker_a \
          $(USER_OBJDIR)/waittest/worker_b \
          $(USER_OBJDIR)/waittest/worker_c

$(USER_OBJDIR)/waittest/worker_a: $(USER_LIB_OBJ) $(USER_WAITTEST_A_OBJ)
	@echo + ld[USER/waittest] $@
	$(V)$(LD) -o $@ $(USER_LDFLAGS) $(USER_LIB_OBJ) $(USER_WAITTEST_A_OBJ) $(GCC_LIBS)
	$(V)$(OBJDUMP) -S $@ > $@.asm
	$(V)$(NM) -n $@ > $@.sym

$(USER_OBJDIR)/waittest/worker_b: $(USER_LIB_OBJ) $(USER_WAITTEST_B_OBJ)
	@echo + ld[USER/waittest] $@
	$(V)$(LD) -o $@ $(USER_LDFLAGS) $(USER_LIB_OBJ) $(USER_WAITTEST_B_OBJ) $(GCC_LIBS)
	$(V)$(OBJDUMP) -S $@ > $@.asm
	$(V)$(NM) -n $@ > $@.sym

$(USER_OBJDIR)/waittest/worker_c: $(USER_LIB_OBJ) $(USER_WAITTEST_C_OBJ)
	@echo + ld[USER/waittest] $@
	$(V)$(LD) -o $@ $(USER_LDFLAGS) $(USER_LIB_OBJ) $(USER_WAITTEST_C_OBJ) $(GCC_LIBS)
	$(V)$(OBJDUMP) -S $@ > $@.asm
	$(V)$(NM) -n $@ > $@.sym

$(USER_OBJDIR)/waittest/%.o: $(USER_DIR)/waittest/%.c
	@echo + cc[USER/waittest] $<
	@mkdir -p $(@D)
	$(V)$(CC) $(USER_CFLAGS) -c -o $@ $<
