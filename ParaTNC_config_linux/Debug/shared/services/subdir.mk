################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/IService.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvEraseStartupConfig.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvGetRunningConfig.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvGetVersionAndId.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadDid.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadDid_test.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadMemory.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadMemory_test.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReset.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvRoutineControl.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvRoutineControl_test.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvSendStartupConfig.cpp 

CPP_DEPS += \
./shared/services/IService.d \
./shared/services/SrvEraseStartupConfig.d \
./shared/services/SrvGetRunningConfig.d \
./shared/services/SrvGetVersionAndId.d \
./shared/services/SrvReadDid.d \
./shared/services/SrvReadDid_test.d \
./shared/services/SrvReadMemory.d \
./shared/services/SrvReadMemory_test.d \
./shared/services/SrvReset.d \
./shared/services/SrvRoutineControl.d \
./shared/services/SrvRoutineControl_test.d \
./shared/services/SrvSendStartupConfig.d 

OBJS += \
./shared/services/IService.o \
./shared/services/SrvEraseStartupConfig.o \
./shared/services/SrvGetRunningConfig.o \
./shared/services/SrvGetVersionAndId.o \
./shared/services/SrvReadDid.o \
./shared/services/SrvReadDid_test.o \
./shared/services/SrvReadMemory.o \
./shared/services/SrvReadMemory_test.o \
./shared/services/SrvReset.o \
./shared/services/SrvRoutineControl.o \
./shared/services/SrvRoutineControl_test.o \
./shared/services/SrvSendStartupConfig.o 


# Each subdirectory must supply rules for building sources it contributes
shared/services/IService.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/IService.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvEraseStartupConfig.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvEraseStartupConfig.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvGetRunningConfig.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvGetRunningConfig.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvGetVersionAndId.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvGetVersionAndId.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadDid.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadDid.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadDid_test.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadDid_test.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadMemory.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadMemory.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadMemory_test.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReadMemory_test.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReset.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvReset.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvRoutineControl.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvRoutineControl.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvRoutineControl_test.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvRoutineControl_test.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvSendStartupConfig.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/services/SrvSendStartupConfig.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-shared-2f-services

clean-shared-2f-services:
	-$(RM) ./shared/services/IService.d ./shared/services/IService.o ./shared/services/SrvEraseStartupConfig.d ./shared/services/SrvEraseStartupConfig.o ./shared/services/SrvGetRunningConfig.d ./shared/services/SrvGetRunningConfig.o ./shared/services/SrvGetVersionAndId.d ./shared/services/SrvGetVersionAndId.o ./shared/services/SrvReadDid.d ./shared/services/SrvReadDid.o ./shared/services/SrvReadDid_test.d ./shared/services/SrvReadDid_test.o ./shared/services/SrvReadMemory.d ./shared/services/SrvReadMemory.o ./shared/services/SrvReadMemory_test.d ./shared/services/SrvReadMemory_test.o ./shared/services/SrvReset.d ./shared/services/SrvReset.o ./shared/services/SrvRoutineControl.d ./shared/services/SrvRoutineControl.o ./shared/services/SrvRoutineControl_test.d ./shared/services/SrvRoutineControl_test.o ./shared/services/SrvSendStartupConfig.d ./shared/services/SrvSendStartupConfig.o

.PHONY: clean-shared-2f-services

