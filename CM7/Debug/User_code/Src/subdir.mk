################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User_code/Src/dispatcher.c \
../User_code/Src/ipc.c \
../User_code/Src/kinematics.c \
../User_code/Src/motors.c \
../User_code/Src/pid.c \
../User_code/Src/sntp_service.c \
../User_code/Src/string_send.c \
../User_code/Src/telemetry.c \
../User_code/Src/test.c \
../User_code/Src/udp.c 

OBJS += \
./User_code/Src/dispatcher.o \
./User_code/Src/ipc.o \
./User_code/Src/kinematics.o \
./User_code/Src/motors.o \
./User_code/Src/pid.o \
./User_code/Src/sntp_service.o \
./User_code/Src/string_send.o \
./User_code/Src/telemetry.o \
./User_code/Src/test.o \
./User_code/Src/udp.o 

C_DEPS += \
./User_code/Src/dispatcher.d \
./User_code/Src/ipc.d \
./User_code/Src/kinematics.d \
./User_code/Src/motors.d \
./User_code/Src/pid.d \
./User_code/Src/sntp_service.d \
./User_code/Src/string_send.d \
./User_code/Src/telemetry.d \
./User_code/Src/test.d \
./User_code/Src/udp.d 


# Each subdirectory must supply rules for building sources it contributes
User_code/Src/%.o User_code/Src/%.su User_code/Src/%.cyclo: ../User_code/Src/%.c User_code/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DCORE_CM7 -DUSE_HAL_DRIVER -DSTM32H755xx -DSTM32_THREAD_SAFE_STRATEGY=2 -DTX_INCLUDE_USER_DEFINE_FILE -DNX_INCLUDE_USER_DEFINE_FILE -DUSE_PWR_LDO_SUPPLY -c -I../Core/Inc -I../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../Drivers/BSP/STM32H7xx_Nucleo -I../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../Drivers/CMSIS/Include -I../Core/ThreadSafe -I../AZURE_RTOS/App -I../NetXDuo/App -I../NetXDuo/Target -I../../Drivers/BSP/Components/lan8742/ -I../../Middlewares/ST/netxduo/common/drivers/ethernet/ -I../../Middlewares/ST/netxduo/addons/dhcp/ -I../../Middlewares/ST/netxduo/common/inc/ -I../../Middlewares/ST/netxduo/ports/cortex_m7/gnu/inc/ -I../../Middlewares/ST/threadx/common/inc/ -I../../Middlewares/ST/threadx/ports/cortex_m7/gnu/inc/ -I../../Middlewares/ST/netxduo/addons/sntp/ -I"C:/Users/sebaw/OneDrive/Robotic arm/Software/H7/MainBoard/Shared/Inc" -I../../Middlewares/ST/netxduo/addons/dns/ -I"C:/Users/sebaw/OneDrive/Robotic arm/Software/H7/MainBoard/CM7/User_code/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-User_code-2f-Src

clean-User_code-2f-Src:
	-$(RM) ./User_code/Src/dispatcher.cyclo ./User_code/Src/dispatcher.d ./User_code/Src/dispatcher.o ./User_code/Src/dispatcher.su ./User_code/Src/ipc.cyclo ./User_code/Src/ipc.d ./User_code/Src/ipc.o ./User_code/Src/ipc.su ./User_code/Src/kinematics.cyclo ./User_code/Src/kinematics.d ./User_code/Src/kinematics.o ./User_code/Src/kinematics.su ./User_code/Src/motors.cyclo ./User_code/Src/motors.d ./User_code/Src/motors.o ./User_code/Src/motors.su ./User_code/Src/pid.cyclo ./User_code/Src/pid.d ./User_code/Src/pid.o ./User_code/Src/pid.su ./User_code/Src/sntp_service.cyclo ./User_code/Src/sntp_service.d ./User_code/Src/sntp_service.o ./User_code/Src/sntp_service.su ./User_code/Src/string_send.cyclo ./User_code/Src/string_send.d ./User_code/Src/string_send.o ./User_code/Src/string_send.su ./User_code/Src/telemetry.cyclo ./User_code/Src/telemetry.d ./User_code/Src/telemetry.o ./User_code/Src/telemetry.su ./User_code/Src/test.cyclo ./User_code/Src/test.d ./User_code/Src/test.o ./User_code/Src/test.su ./User_code/Src/udp.cyclo ./User_code/Src/udp.d ./User_code/Src/udp.o ./User_code/Src/udp.su

.PHONY: clean-User_code-2f-Src

