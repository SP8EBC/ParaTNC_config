################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ConfigVer0.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ConfigVer0_test.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ConfigVer1.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/IConfig.cpp \
/home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ValidateVer0.cpp 

CPP_DEPS += \
./shared/config/ConfigVer0.d \
./shared/config/ConfigVer0_test.d \
./shared/config/ConfigVer1.d \
./shared/config/IConfig.d \
./shared/config/ValidateVer0.d 

OBJS += \
./shared/config/ConfigVer0.o \
./shared/config/ConfigVer0_test.o \
./shared/config/ConfigVer1.o \
./shared/config/IConfig.o \
./shared/config/ValidateVer0.o 


# Each subdirectory must supply rules for building sources it contributes
shared/config/ConfigVer0.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ConfigVer0.cpp shared/config/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/config/ConfigVer0_test.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ConfigVer0_test.cpp shared/config/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/config/ConfigVer1.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ConfigVer1.cpp shared/config/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/config/IConfig.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/IConfig.cpp shared/config/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

shared/config/ValidateVer0.o: /home/mateusz/Documents/___STM32/ParaTNC_config/shared/config/ValidateVer0.cpp shared/config/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++17 -D_XOPEN_SOURCE=600 -I../../shared -I../ -I../.. -I../lib/nlohman_json_3_7_1/include -I../lib/ctable-master/src -I../src/ -I../lib/wjwwood_serial/include -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-shared-2f-config

clean-shared-2f-config:
	-$(RM) ./shared/config/ConfigVer0.d ./shared/config/ConfigVer0.o ./shared/config/ConfigVer0_test.d ./shared/config/ConfigVer0_test.o ./shared/config/ConfigVer1.d ./shared/config/ConfigVer1.o ./shared/config/IConfig.d ./shared/config/IConfig.o ./shared/config/ValidateVer0.d ./shared/config/ValidateVer0.o

.PHONY: clean-shared-2f-config

