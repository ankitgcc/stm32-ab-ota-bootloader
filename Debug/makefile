################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32L1xx_HAL_Driver/Src/subdir.mk
-include Core/WIZNET/W5500/subdir.mk
-include Core/WIZNET/Internet/httpServer/subdir.mk
-include Core/WIZNET/Internet/TFTP/subdir.mk
-include Core/WIZNET/Internet/SNTP/subdir.mk
-include Core/WIZNET/Internet/SNMP/subdir.mk
-include Core/WIZNET/Internet/MQTT/MQTTPacket/src/subdir.mk
-include Core/WIZNET/Internet/MQTT/subdir.mk
-include Core/WIZNET/Internet/DNS/subdir.mk
-include Core/WIZNET/Internet/DHCP6/subdir.mk
-include Core/WIZNET/Internet/DHCP/subdir.mk
-include Core/WIZNET/Internet/AAC/subdir.mk
-include Core/WIZNET/Ethernet/W6300/subdir.mk
-include Core/WIZNET/Ethernet/W6100/subdir.mk
-include Core/WIZNET/Ethernet/W5500/subdir.mk
-include Core/WIZNET/Ethernet/W5300/subdir.mk
-include Core/WIZNET/Ethernet/W5200/subdir.mk
-include Core/WIZNET/Ethernet/W5100S/subdir.mk
-include Core/WIZNET/Ethernet/W5100/subdir.mk
-include Core/WIZNET/Ethernet/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := bootloader_2
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
bootloader_2.elf \

MAP_FILES += \
bootloader_2.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
bootloader_2.list \


# All Target
all: main-build

# Main-build Target
main-build: bootloader_2.elf secondary-outputs

# Tool invocations
bootloader_2.elf bootloader_2.map: $(OBJS) $(USER_OBJS) /Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/STM32L152RETX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "bootloader_2.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m3 -T"/Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/STM32L152RETX_FLASH.ld" --specs=nosys.specs -Wl,-Map="bootloader_2.map" -Wl,--gc-sections -static --specs=nano.specs -mfloat-abi=soft -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

bootloader_2.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "bootloader_2.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) bootloader_2.elf bootloader_2.list bootloader_2.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
