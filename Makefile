# ===============================
# Cortex-M3 Embedded Debug Labs
# ===============================
.DEFAULT_GOAL := help

PROJECT_ROOT := $(CURDIR)
export PROJECT_ROOT

LABS := \
       lab00_cross_compile \
       lab00_uefi_memory_map_edk2 \
       lab01_core_registers \
       lab02_interrupt_control \
       lab03_svc_exception \
       lab04_stack_frame \
       lab05_privilege_stack \
       lab06_startup_runtime \
       lab07_optimization \
       lab08_uart_register \
       lab09_uart_polling \
       lab10_uart_interrupt \
       lab11_uart_ringbuffer \
       lab12_uart_driver_abstraction \
       lab13_i2c_transaction \
       lab14_mps2_mmio_i2c \
       lab15_spi_transaction \
       lab16_hardware_spi_controller \
       lab17_pcie_host_config \
       lab18_pcie_enumeration \
       lab19_pcie_bar_resource_zephyr \
       lab20_uart_async_rx_manager_zephyr \
       lab21_i2c_register_update_zephyr \
       lab22_spi_command_read_zephyr \
       lab23_flash_boot_event_logger_zephyr \
       lab24_eeprom_fault_logger_zephyr \
       lab25_watchdog_heartbeat_zephyr \
       lab26_dma_transfer_queue_zephyr \
       lab27_ethernet_mac_filter_zephyr \
       lab28_uefi_memory_map_zephyr \
       labh1_ahb_pcie_host_bridge \
       labh2_pcie_transaction_model \
       labh3_fpga_pcie_root_port

# ARMv8-A labs use a separate toolchain
ARMV8_LABS := \
       labv8a00_aarch64_cross_compile \
       labv8a01_aarch64_core_registers \
       labv8a02_aarch64_interrupt_control \
       labv8a03_aarch64_svc_exception \
       labv8a04_aarch64_stack_frame \
       labv8a05_aarch64_privilege_stack

# EDK II / UEFI (opt-in AArch64 target)
include platform/edk2/Makefile.root

LAB_DIR := labs

.PHONY: all clean run debug gdb dump doctor test help list $(LABS) $(ARMV8_LABS)

doctor:
	@CORTEX_ROOT="${CORTEX_ROOT}" ./scripts/doctor.sh

test:
	@sh tests/test-doctor.sh
	@sh tests/test-resolve-lab.sh

# ===============================
# Build every lab
# ===============================
all:
	@for lab in $(LABS); do \
		echo "=========================================="; \
		echo "Building $$lab"; \
		echo "=========================================="; \
                $(MAKE) -C $(LAB_DIR)/$$lab || exit $$?; \
	done

# ===============================
# Clean every lab
# ===============================
clean:
	@for lab in $(LABS) $(ARMV8_LABS); do \
		echo "Cleaning $$lab"; \
		$(MAKE) -C $(LAB_DIR)/$$lab clean; \
	done

# ===============================
# Build a single lab
# Example:
#     make lab00_cross_compile
# ===============================
$(LABS) $(ARMV8_LABS):
	@$(MAKE) -C $(LAB_DIR)/$@

# ===============================
# Show supported labs
# ===============================
list:
	@printf "%s\n" $(LABS) $(ARMV8_LABS)

# ===============================
# Run / Debug / GDB
# ===============================
RESOLVE_LAB := ./scripts/resolve-lab.sh

ifeq ($(LAB),)
run:
	$(error Usage: make run LAB=<lab_name|number>)
debug:
	$(error Usage: make debug LAB=<lab_name|number>)
gdb:
	$(error Usage: make gdb LAB=<lab_name|number>)
dump:
	$(error Usage: make dump LAB=<lab_name|number>)
else
run:
	@lab="$$( $(RESOLVE_LAB) "$(LAB)" )" && \
	$(MAKE) -C $(LAB_DIR)/$$lab run
debug:
	@lab="$$( $(RESOLVE_LAB) "$(LAB)" )" && \
	$(MAKE) -C $(LAB_DIR)/$$lab debug
gdb:
	@lab="$$( $(RESOLVE_LAB) "$(LAB)" )" && \
	$(MAKE) -C $(LAB_DIR)/$$lab gdb
dump:
	@lab="$$( $(RESOLVE_LAB) "$(LAB)" )" && \
	$(MAKE) -C $(LAB_DIR)/$$lab dump
endif

# ===============================
# Help
# ===============================
help:
	@echo ""
	@echo "Cortex-M3 Embedded Debug Labs"
	@echo ""
	@echo "Usage:"
	@echo " make doctor     Check toolchain and external dependencies"
	@echo " make test       Run repository unit tests"
	@echo " make            Build all labs"
	@echo " make all        Build all labs"
	@echo " make clean      Clean all labs"
	@echo " make list       List all labs "
	@echo " make run LAB=<lab_name>       "
	@echo " make debug LAB=<lab_name>     "
	@echo " make gdb LAB=<lab_name>       "
	@echo " make dump LAB=<lab_name>       "
	@echo ""
	@echo "Build a single lab:"
	@for lab in $(LABS) $(ARMV8_LABS); do \
		echo " make $$lab"; \
	done
	@echo ""
