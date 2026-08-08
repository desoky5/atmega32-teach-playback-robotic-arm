################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include MCAL/WDT/subdir.mk
-include MCAL/TWI/subdir.mk
-include MCAL/TIMR/subdir.mk
-include MCAL/GIE/subdir.mk
-include MCAL/EXTI/subdir.mk
-include MCAL/DIO/subdir.mk
-include HAL/stepper/subdir.mk
-include HAL/LCD/subdir.mk
-include HAL/KPD/subdir.mk
-include APP/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
LSS += \
atmega32-teach-playback-robotic-arm.lss \

FLASH_IMAGE += \
atmega32-teach-playback-robotic-arm.hex \

EEPROM_IMAGE += \
atmega32-teach-playback-robotic-arm.eep \

SIZEDUMMY += \
sizedummy \


# All Target
all: atmega32-teach-playback-robotic-arm.elf secondary-outputs

# Tool invocations
atmega32-teach-playback-robotic-arm.elf: $(OBJS) $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: AVR C Linker'
	avr-gcc -Wl,-Map,atmega32-teach-playback-robotic-arm.map -mmcu=atmega32 -o "atmega32-teach-playback-robotic-arm.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

atmega32-teach-playback-robotic-arm.lss: atmega32-teach-playback-robotic-arm.elf
	@echo 'Invoking: AVR Create Extended Listing'
	-avr-objdump -h -S atmega32-teach-playback-robotic-arm.elf  >"atmega32-teach-playback-robotic-arm.lss"
	@echo 'Finished building: $@'
	@echo ' '

atmega32-teach-playback-robotic-arm.hex: atmega32-teach-playback-robotic-arm.elf
	@echo 'Create Flash image (ihex format)'
	-avr-objcopy -R .eeprom -R .fuse -R .lock -R .signature -O ihex atmega32-teach-playback-robotic-arm.elf  "atmega32-teach-playback-robotic-arm.hex"
	@echo 'Finished building: $@'
	@echo ' '

atmega32-teach-playback-robotic-arm.eep: atmega32-teach-playback-robotic-arm.elf
	@echo 'Create eeprom image (ihex format)'
	-avr-objcopy -j .eeprom --no-change-warnings --change-section-lma .eeprom=0 -O ihex atmega32-teach-playback-robotic-arm.elf  "atmega32-teach-playback-robotic-arm.eep"
	@echo 'Finished building: $@'
	@echo ' '

sizedummy: atmega32-teach-playback-robotic-arm.elf
	@echo 'Invoking: Print Size'
	-avr-size --format=avr --mcu=atmega32 atmega32-teach-playback-robotic-arm.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(FLASH_IMAGE)$(ELFS)$(OBJS)$(ASM_DEPS)$(EEPROM_IMAGE)$(S_DEPS)$(SIZEDUMMY)$(S_UPPER_DEPS)$(LSS)$(C_DEPS) atmega32-teach-playback-robotic-arm.elf
	-@echo ' '

secondary-outputs: $(LSS) $(FLASH_IMAGE) $(EEPROM_IMAGE) $(SIZEDUMMY)

.PHONY: all clean dependents
.SECONDARY:

-include ../makefile.targets
