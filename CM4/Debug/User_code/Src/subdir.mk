################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User_code/Src/fdcan.c \
../User_code/Src/ipc.c \
../User_code/Src/message_sender.c \
../User_code/Src/motors.c \
../User_code/Src/pid.c \
../User_code/Src/telemetry.c 

OBJS += \
./User_code/Src/fdcan.o \
./User_code/Src/ipc.o \
./User_code/Src/message_sender.o \
./User_code/Src/motors.o \
./User_code/Src/pid.o \
./User_code/Src/telemetry.o 

C_DEPS += \
./User_code/Src/fdcan.d \
./User_code/Src/ipc.d \
./User_code/Src/message_sender.d \
./User_code/Src/motors.d \
./User_code/Src/pid.d \
./User_code/Src/telemetry.d 


# Each subdirectory must supply rules for building sources it contributes
User_code/Src/%.o User_code/Src/%.su User_code/Src/%.cyclo: ../User_code/Src/%.c User_code/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DCORE_CM4 -DUSE_HAL_DRIVER -DSTM32H755xx -DUSE_PWR_DIRECT_SMPS_SUPPLY -c -I../Core/Inc -I../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../Drivers/BSP/STM32H7xx_Nucleo -I../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../Drivers/CMSIS/Include -I"C:/Users/sebaw/OneDrive/Robotic arm/Software/H7/MainBoard/Shared/Inc" -I"C:/Users/sebaw/OneDrive/Robotic arm/Software/H7/MainBoard/CM4/User_code/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-User_code-2f-Src

clean-User_code-2f-Src:
	-$(RM) ./User_code/Src/fdcan.cyclo ./User_code/Src/fdcan.d ./User_code/Src/fdcan.o ./User_code/Src/fdcan.su ./User_code/Src/ipc.cyclo ./User_code/Src/ipc.d ./User_code/Src/ipc.o ./User_code/Src/ipc.su ./User_code/Src/message_sender.cyclo ./User_code/Src/message_sender.d ./User_code/Src/message_sender.o ./User_code/Src/message_sender.su ./User_code/Src/motors.cyclo ./User_code/Src/motors.d ./User_code/Src/motors.o ./User_code/Src/motors.su ./User_code/Src/pid.cyclo ./User_code/Src/pid.d ./User_code/Src/pid.o ./User_code/Src/pid.su ./User_code/Src/telemetry.cyclo ./User_code/Src/telemetry.d ./User_code/Src/telemetry.o ./User_code/Src/telemetry.su

.PHONY: clean-User_code-2f-Src

