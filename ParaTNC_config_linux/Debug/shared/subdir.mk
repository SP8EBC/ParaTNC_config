################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/event_log.c 

C_DEPS += \
./shared/event_log.d 

OBJS += \
./shared/event_log.o 


# Each subdirectory must supply rules for building sources it contributes
shared/event_log.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/event_log.c shared/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C Compiler'
	gcc -D_XOPEN_SOURCE=600 -I../src/ -I../lib/ctable-master/src -I../../shared -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-shared

clean-shared:
	-$(RM) ./shared/event_log.d ./shared/event_log.o

.PHONY: clean-shared

