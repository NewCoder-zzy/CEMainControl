################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANCMD/CANCmd.c 

OBJS += \
./CANCMD/CANCmd.o 

C_DEPS += \
./CANCMD/CANCmd.d 


# Each subdirectory must supply rules for building sources it contributes
CANCMD/%.o CANCMD/%.su CANCMD/%.cyclo: ../CANCMD/%.c CANCMD/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I"D:/HaerthWork/project/CEMainControl/CEMainControl/CANCMD" -I"D:/HaerthWork/project/CEMainControl/CEMainControl/Hardwork" -I"D:/HaerthWork/project/CEMainControl/CEMainControl/User" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-CANCMD

clean-CANCMD:
	-$(RM) ./CANCMD/CANCmd.cyclo ./CANCMD/CANCmd.d ./CANCMD/CANCmd.o ./CANCMD/CANCmd.su

.PHONY: clean-CANCMD

