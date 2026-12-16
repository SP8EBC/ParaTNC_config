################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/exceptions/NotSupportedEx.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/exceptions/TimeoutE.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/exceptions/TransmissionFailedEx.cpp 

CPP_DEPS += \
./shared/exceptions/NotSupportedEx.d \
./shared/exceptions/TimeoutE.d \
./shared/exceptions/TransmissionFailedEx.d 

OBJS += \
./shared/exceptions/NotSupportedEx.o \
./shared/exceptions/TimeoutE.o \
./shared/exceptions/TransmissionFailedEx.o 


# Each subdirectory must supply rules for building sources it contributes
shared/exceptions/NotSupportedEx.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/exceptions/NotSupportedEx.cpp shared/exceptions/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/exceptions/TimeoutE.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/exceptions/TimeoutE.cpp shared/exceptions/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/exceptions/TransmissionFailedEx.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/exceptions/TransmissionFailedEx.cpp shared/exceptions/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-shared-2f-exceptions

clean-shared-2f-exceptions:
	-$(RM) ./shared/exceptions/NotSupportedEx.d ./shared/exceptions/NotSupportedEx.o ./shared/exceptions/TimeoutE.d ./shared/exceptions/TimeoutE.o ./shared/exceptions/TransmissionFailedEx.d ./shared/exceptions/TransmissionFailedEx.o

.PHONY: clean-shared-2f-exceptions

