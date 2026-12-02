TOP_DIR = ..
DIR = config

# Variables.

include $(TOP_DIR)/Vars.mk

include $(TARGET_SYS)/Target.mk
include $(HOST_SYS)/Host.mk

# Rules.

all: $(CONFIG_BUILD_DIR)/include/bits/config.h $(TEST_CONFIG_BUILD_DIR)/retrolibc_config.h
	@echo -n

$(CONFIG_BUILD_DIR)/include/bits/config.h:
	mkdir -p $(CONFIG_BUILD_DIR)/include/bits
	[ -x ./$(TARGET_SYS)/config.sh ] || chmod 755 ./$(TARGET_SYS)/config.sh
	./$(TARGET_SYS)/config.sh target $(TARGET_OPTS) > $(CONFIG_BUILD_DIR)/include/bits/config.h

$(TEST_CONFIG_BUILD_DIR)/retrolibc_config.h:
	mkdir -p $(TEST_CONFIG_BUILD_DIR)
	[ -x ./$(HOST_SYS)/config.sh ] || chmod 755 ./$(HOST_SYS)/config.sh
	./$(HOST_SYS)/config.sh host $(HOST_OPTS) > $(TEST_CONFIG_BUILD_DIR)/retrolibc_config.h

gen_config: $(CONFIG_BUILD_DIR)/include/bits/config.h $(TEST_CONFIG_BUILD_DIR)/retrolibc_config.h
	@echo -n

test: $(CONFIG_BUILD_DIR)/include/bits/config.h $(TEST_CONFIG_BUILD_DIR)/retrolibc_config.h
	@echo -n

run_test: test
	@echo -n

clean:
	@echo -n

clean_test:
	@echo -n

clean_deps:
	@echo -n

clean_config:
	rm -f $(CONFIG_BUILD_DIR)/include/bits/config.h
	rm -f $(TEST_CONFIG_BUILD_DIR)/retrolibc_config.h
