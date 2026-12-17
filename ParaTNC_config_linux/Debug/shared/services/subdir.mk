################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../../shared/services/IService.cpp \
../../shared/services/SrvEraseStartupConfig.cpp \
../../shared/services/SrvGetRunningConfig.cpp \
../../shared/services/SrvGetVersionAndId.cpp \
../../shared/services/SrvReadDid.cpp \
../../shared/services/SrvReadDid_test.cpp \
../../shared/services/SrvReadMemory.cpp \
../../shared/services/SrvReadMemory_test.cpp \
../../shared/services/SrvReset.cpp \
../../shared/services/SrvRoutineControl.cpp \
../../shared/services/SrvRoutineControl_test.cpp \
../../shared/services/SrvSendStartupConfig.cpp 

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
shared/services/IService.o: ../../shared/services/IService.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvEraseStartupConfig.o: ../../shared/services/SrvEraseStartupConfig.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvGetRunningConfig.o: ../../shared/services/SrvGetRunningConfig.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvGetVersionAndId.o: ../../shared/services/SrvGetVersionAndId.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadDid.o: ../../shared/services/SrvReadDid.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadDid_test.o: ../../shared/services/SrvReadDid_test.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadMemory.o: ../../shared/services/SrvReadMemory.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReadMemory_test.o: ../../shared/services/SrvReadMemory_test.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvReset.o: ../../shared/services/SrvReset.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvRoutineControl.o: ../../shared/services/SrvRoutineControl.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvRoutineControl_test.o: ../../shared/services/SrvRoutineControl_test.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/services/SrvSendStartupConfig.o: ../../shared/services/SrvSendStartupConfig.cpp shared/services/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-shared-2f-services

clean-shared-2f-services:
	-$(RM) ./shared/services/IService.d ./shared/services/IService.o ./shared/services/SrvEraseStartupConfig.d ./shared/services/SrvEraseStartupConfig.o ./shared/services/SrvGetRunningConfig.d ./shared/services/SrvGetRunningConfig.o ./shared/services/SrvGetVersionAndId.d ./shared/services/SrvGetVersionAndId.o ./shared/services/SrvReadDid.d ./shared/services/SrvReadDid.o ./shared/services/SrvReadDid_test.d ./shared/services/SrvReadDid_test.o ./shared/services/SrvReadMemory.d ./shared/services/SrvReadMemory.o ./shared/services/SrvReadMemory_test.d ./shared/services/SrvReadMemory_test.o ./shared/services/SrvReset.d ./shared/services/SrvReset.o ./shared/services/SrvRoutineControl.d ./shared/services/SrvRoutineControl.o ./shared/services/SrvRoutineControl_test.d ./shared/services/SrvRoutineControl_test.o ./shared/services/SrvSendStartupConfig.d ./shared/services/SrvSendStartupConfig.o

.PHONY: clean-shared-2f-services

