################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/encoder_speed.c \
../code/motor_control.c \
../code/pi_uart.c 

COMPILED_SRCS += \
code/encoder_speed.src \
code/motor_control.src \
code/pi_uart.src 

C_DEPS += \
code/encoder_speed.d \
code/motor_control.d \
code/pi_uart.d 

OBJS += \
code/encoder_speed.o \
code/motor_control.o \
code/pi_uart.o 


# Each subdirectory must supply rules for building sources it contributes
code/encoder_speed.src: ../code/encoder_speed.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fE:/infineon_project/E04_pwm_demo/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/encoder_speed.o: code/encoder_speed.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/motor_control.src: ../code/motor_control.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fE:/infineon_project/E04_pwm_demo/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/motor_control.o: code/motor_control.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/pi_uart.src: ../code/pi_uart.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fE:/infineon_project/E04_pwm_demo/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/pi_uart.o: code/pi_uart.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code

clean-code:
	-$(RM) code/encoder_speed.d code/encoder_speed.o code/encoder_speed.src code/motor_control.d code/motor_control.o code/motor_control.src code/pi_uart.d code/pi_uart.o code/pi_uart.src

.PHONY: clean-code

