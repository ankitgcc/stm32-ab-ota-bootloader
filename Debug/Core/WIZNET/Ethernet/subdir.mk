################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/WIZNET/Ethernet/socket.c \
../Core/WIZNET/Ethernet/wizchip_conf.c 

OBJS += \
./Core/WIZNET/Ethernet/socket.o \
./Core/WIZNET/Ethernet/wizchip_conf.o 

C_DEPS += \
./Core/WIZNET/Ethernet/socket.d \
./Core/WIZNET/Ethernet/wizchip_conf.d 


# Each subdirectory must supply rules for building sources it contributes
Core/WIZNET/Ethernet/%.o Core/WIZNET/Ethernet/%.su Core/WIZNET/Ethernet/%.cyclo: ../Core/WIZNET/Ethernet/%.c Core/WIZNET/Ethernet/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG '-D_WIZCHIP_ = W5500' -DUSE_HAL_DRIVER -DSTM32L152xE -c -I../Core/Inc -I"/Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/Core/WIZNET/Internet/DHCP" -I"/Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/Core/WIZNET/Ethernet/W5500" -I"/Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/Core/WIZNET" -I"/Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/Core/WIZNET/Ethernet" -I"/Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/Core/WIZNET/Internet" -I"/Users/ankitgote/STM32CubeIDE/sample_workspace/bootloader_2/Core/WIZNET/W5500" -I../Drivers/STM32L1xx_HAL_Driver/Inc -I../Drivers/STM32L1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32L1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-WIZNET-2f-Ethernet

clean-Core-2f-WIZNET-2f-Ethernet:
	-$(RM) ./Core/WIZNET/Ethernet/socket.cyclo ./Core/WIZNET/Ethernet/socket.d ./Core/WIZNET/Ethernet/socket.o ./Core/WIZNET/Ethernet/socket.su ./Core/WIZNET/Ethernet/wizchip_conf.cyclo ./Core/WIZNET/Ethernet/wizchip_conf.d ./Core/WIZNET/Ethernet/wizchip_conf.o ./Core/WIZNET/Ethernet/wizchip_conf.su

.PHONY: clean-Core-2f-WIZNET-2f-Ethernet

