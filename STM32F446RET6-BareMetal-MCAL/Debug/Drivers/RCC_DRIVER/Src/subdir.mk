################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/RCC_DRIVER/Src/stm32f4xx_rcc.c 

OBJS += \
./Drivers/RCC_DRIVER/Src/stm32f4xx_rcc.o 

C_DEPS += \
./Drivers/RCC_DRIVER/Src/stm32f4xx_rcc.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/RCC_DRIVER/Src/%.o Drivers/RCC_DRIVER/Src/%.su Drivers/RCC_DRIVER/Src/%.cyclo: ../Drivers/RCC_DRIVER/Src/%.c Drivers/RCC_DRIVER/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RCTx -c -I"/Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/RCC_DRIVER/Inc" -I../Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-RCC_DRIVER-2f-Src

clean-Drivers-2f-RCC_DRIVER-2f-Src:
	-$(RM) ./Drivers/RCC_DRIVER/Src/stm32f4xx_rcc.cyclo ./Drivers/RCC_DRIVER/Src/stm32f4xx_rcc.d ./Drivers/RCC_DRIVER/Src/stm32f4xx_rcc.o ./Drivers/RCC_DRIVER/Src/stm32f4xx_rcc.su

.PHONY: clean-Drivers-2f-RCC_DRIVER-2f-Src

