### get external defined data
include ../target.cfg

### App
APP_NAME := lora_pkt_fwd

### Paths / toolchain
LGW_PATH ?= ../libloragw
LIB_PATH ?= ../libtools
CROSS_COMPILE ?=
CC := $(CROSS_COMPILE)gcc
AR := $(CROSS_COMPILE)ar

OBJDIR   := obj
INCLUDES := $(wildcard inc/*.h)

include $(LGW_PATH)/library.cfg
RELEASE_VERSION := $(shell cat ../VERSION)

### C / LD flags
CFLAGS := -O2 -Wall -Wextra -std=c99 \
          -Iinc -I. -I$(LGW_PATH)/inc -I$(LIB_PATH)/inc \
          -g3 -fno-omit-frame-pointer -fstack-protector-strong
VFLAG  := -DVERSION_STRING="\"$(RELEASE_VERSION)\""

# Make your pthread wrapper pick this up (2 MiB)
CFLAGS += -DTHREAD_STACK_SIZE=$$((2*1024*1024))

LDFLAGS ?=
LIBS    := -L$(LGW_PATH) -L$(LIB_PATH) -lloragw -ltinymt32 -lpthread -lm -lrt

### HAL headers that may exist
LGW_INC :=
ifneq ($(wildcard $(LGW_PATH)/inc/config.h),)
  LGW_INC += $(LGW_PATH)/inc/config.h
endif
LGW_INC += $(LGW_PATH)/inc/loragw_hal.h

### Sources
PF_SRC   := src/jitqueue.c src/$(APP_NAME).c
PF_OBJS  := $(patsubst src/%.c,$(OBJDIR)/%.o,$(PF_SRC))

# Helpers from libtools/src
PARSON_SRC := $(LIB_PATH)/src/parson.c
BASE64_SRC := $(LIB_PATH)/src/base64.c

# sanity
ifneq ($(wildcard $(PARSON_SRC)),)
else
  $(error parson.c not found at $(PARSON_SRC))
endif
ifneq ($(wildcard $(BASE64_SRC)),)
else
  $(error base64.c not found at $(BASE64_SRC))
endif

EXT_OBJS := $(OBJDIR)/parson.o $(OBJDIR)/base64.o
OBJS := $(PF_OBJS) $(EXT_OBJS)

### Targets
all: $(APP_NAME)

clean:
	@rm -f $(OBJDIR)/*.o $(APP_NAME)

# Optional install helpers
ifneq ($(strip $(TARGET_IP)),)
 ifneq ($(strip $(TARGET_DIR)),)
  ifneq ($(strip $(TARGET_USR)),)
install: $(APP_NAME)
	@echo "---- Copying packet_forwarder files to $(TARGET_IP):$(TARGET_DIR)"
	@ssh $(TARGET_USR)@$(TARGET_IP) "mkdir -p $(TARGET_DIR)"
	@scp $(APP_NAME) $(TARGET_USR)@$(TARGET_IP):$(TARGET_DIR)

install_conf:
	@echo "---- Copying packet_forwarder conf files to $(TARGET_IP):$(TARGET_DIR)"
	@ssh $(TARGET_USR)@$(TARGET_IP) "mkdir -p $(TARGET_DIR)"
	@scp global_conf.json.sx1250.* $(TARGET_USR)@$(TARGET_IP):$(TARGET_DIR)
	@scp global_conf.json.sx1255.* $(TARGET_USR)@$(TARGET_IP):$(TARGET_DIR)
	@scp global_conf.json.sx1257.* $(TARGET_USR)@$(TARGET_IP):$(TARGET_DIR)
  else
	@echo "ERROR: TARGET_USR is not configured in target.cfg"
  endif
 else
	@echo "ERROR: TARGET_DIR is not configured in target.cfg"
 endif
else
	@echo "ERROR: TARGET_IP is not configured in target.cfg"
endif

### Build rules
$(OBJDIR):
	@mkdir -p $(OBJDIR)

# packet_forwarder sources
$(OBJDIR)/%.o: src/%.c $(INCLUDES) | $(OBJDIR)
	$(CC) -c $(CFLAGS) $(VFLAG) $< -o $@

# libtools helpers
$(OBJDIR)/parson.o: $(PARSON_SRC) | $(OBJDIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(OBJDIR)/base64.o: $(BASE64_SRC) | $(OBJDIR)
	$(CC) -c $(CFLAGS) $< -o $@

### Link
$(APP_NAME): $(OBJS) $(LGW_PATH)/libloragw.a
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(LIBS)

### EOF

