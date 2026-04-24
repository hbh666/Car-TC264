################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/orange_pi_uart.c 

COMPILED_SRCS += \
code/orange_pi_uart.src 

C_DEPS += \
code/orange_pi_uart.d 

OBJS += \
code/orange_pi_uart.o 


# Each subdirectory must supply rules for building sources it contributes
code/orange_pi_uart.src: ../code/orange_pi_uart.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fE:/infineon_project/E04_pwm_demo/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/orange_pi_uart.o: code/orange_pi_uart.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code

clean-code:
	-$(RM) code/orange_pi_uart.d code/orange_pi_uart.o code/orange_pi_uart.src

.PHONY: clean-code

