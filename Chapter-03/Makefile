CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2
LDFLAGS ?= -lrt -lpthread
OUTDIR := output

LINUX_SRCS := \
	01_Process_Concept_and_Creation/01_memory_layout.c \
	01_Process_Concept_and_Creation/02_linux_process_creation.c \
	02_Shared_Memory_IPC/04_producer_consumer_buffer.c \
	02_Shared_Memory_IPC/05_consumer_shared_memory.c \
	02_Shared_Memory_IPC/12_posix_shm_producer.c \
	02_Shared_Memory_IPC/13_posix_shm_consumer.c \
	03_Message_Passing_IPC/11_producer_msg_passing.c \
	03_Message_Passing_IPC/11_consumer_msg_passing.c \
	04_Pipes/14_unix_pipe.c \
	$(wildcard 06_Exam_Fork_Exercises/*.c)

TARGETS := $(patsubst %.c,$(OUTDIR)/%,$(notdir $(LINUX_SRCS)))

all: $(OUTDIR) $(TARGETS) java

$(OUTDIR):
	mkdir -p $(OUTDIR)

define BUILD_RULE
$(OUTDIR)/$(notdir $(basename $(1))): $(1) | $(OUTDIR)
	$$(CC) $$(CFLAGS) $$< -o $$@ $$(LDFLAGS)
endef

$(foreach src,$(LINUX_SRCS),$(eval $(call BUILD_RULE,$(src))))

java:
	@if command -v javac >/dev/null 2>&1; then \
		javac 05_Client_Server_Sockets/*.java; \
	fi

clean:
	rm -rf $(OUTDIR)
	rm -f 05_Client_Server_Sockets/*.class

.PHONY: all clean java
