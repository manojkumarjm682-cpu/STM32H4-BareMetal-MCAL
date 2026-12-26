################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/UART_DRIVER/src/uart.c \
../Drivers/UART_DRIVER/src/uart_cfg.c 

OBJS += \
./Drivers/UART_DRIVER/src/uart.o \
./Drivers/UART_DRIVER/src/uart_cfg.o 

C_DEPS += \
./Drivers/UART_DRIVER/src/uart.d \
./Drivers/UART_DRIVER/src/uart_cfg.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/UART_DRIVER/src/uart.o: ../Drivers/UART_DRIVER/src/uart.c Drivers/UART_DRIVER/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RCTx -c -I"/Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/UART_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/RCC_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/GPIO_DRIVER/Inc" -I../Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/UART_DRIVER/src/uart_cfg.o: ../Drivers/UART_DRIVER/src/uart_cfg.c Drivers/UART_DRIVER/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RCTx -c -I"/Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/UART_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/GPIO_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/RCC_DRIVER/Inc" -I../Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-UART_DRIVER-2f-src

clean-Drivers-2f-UART_DRIVER-2f-src:
	-$(RM) ./Drivers/UART_DRIVER/src/uart.cyclo ./Drivers/UART_DRIVER/src/uart.d ./Drivers/UART_DRIVER/src/uart.o ./Drivers/UART_DRIVER/src/uart.su ./Drivers/UART_DRIVER/src/uart_cfg.cyclo ./Drivers/UART_DRIVER/src/uart_cfg.d ./Drivers/UART_DRIVER/src/uart_cfg.o ./Drivers/UART_DRIVER/src/uart_cfg.su

.PHONY: clean-Drivers-2f-UART_DRIVER-2f-src

