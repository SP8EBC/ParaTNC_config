################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/serial/Serial.cpp \
../src/serial/SerialPromptUserForPort.cpp \
../src/serial/SerialRxBackgroundWorker.cpp 

CPP_DEPS += \
./src/serial/Serial.d \
./src/serial/SerialPromptUserForPort.d \
./src/serial/SerialRxBackgroundWorker.d 

OBJS += \
./src/serial/Serial.o \
./src/serial/SerialPromptUserForPort.o \
./src/serial/SerialRxBackgroundWorker.o 


# Each subdirectory must supply rules for building sources it contributes
src/serial/%.o: ../src/serial/%.cpp src/serial/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-serial

clean-src-2f-serial:
	-$(RM) ./src/serial/Serial.d ./src/serial/Serial.o ./src/serial/SerialPromptUserForPort.d ./src/serial/SerialPromptUserForPort.o ./src/serial/SerialRxBackgroundWorker.d ./src/serial/SerialRxBackgroundWorker.o

.PHONY: clean-src-2f-serial

