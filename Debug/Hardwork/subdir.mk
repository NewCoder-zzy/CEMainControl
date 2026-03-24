################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Hardwork/DNA.c \
../Hardwork/TPC116S8_config.c \
../Hardwork/wk2124.c 

OBJS += \
./Hardwork/DNA.o \
./Hardwork/TPC116S8_config.o \
./Hardwork/wk2124.o 

C_DEPS += \
./Hardwork/DNA.d \
./Hardwork/TPC116S8_config.d \
./Hardwork/wk2124.d 


# Each subdirectory must supply rules for building sources it contributes
Hardwork/%.o Hardwork/%.su Hardwork/%.cyclo: ../Hardwork/%.c Hardwork/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I"D:/HaerthWork/project/CEMainControl/CEMainControl/CANCMD" -I"D:/HaerthWork/project/CEMainControl/CEMainControl/Hardwork" -I"D:/HaerthWork/project/CEMainControl/CEMainControl/User" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Hardwork

clean-Hardwork:
	-$(RM) ./Hardwork/DNA.cyclo ./Hardwork/DNA.d ./Hardwork/DNA.o ./Hardwork/DNA.su ./Hardwork/TPC116S8_config.cyclo ./Hardwork/TPC116S8_config.d ./Hardwork/TPC116S8_config.o ./Hardwork/TPC116S8_config.su ./Hardwork/wk2124.cyclo ./Hardwork/wk2124.d ./Hardwork/wk2124.o ./Hardwork/wk2124.su

.PHONY: clean-Hardwork

