cmake_minimum_required(VERSION 3.20)

# 设置工具链文件
set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi-gcc.cmake)

# 项目名称
project(STM32F407_Template C ASM)

# MCU 配置
set(MCU_FAMILY STM32F4xx)
set(MCU_MODEL STM32F407xx)
set(CPU_PARAMETERS
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
)

# 链接脚本
set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/STM32F407ZGTx_FLASH.ld)

# 编译选项
set(COMMON_FLAGS
    ${CPU_PARAMETERS}
    -Wall
    -fdata-sections
    -ffunction-sections
    -fno-common
    -fmessage-length=0
)

# Debug/Release 配置
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    list(APPEND COMMON_FLAGS -Og -g3 -gdwarf-2)
else()
    list(APPEND COMMON_FLAGS -Os)
endif()

# 预处理器定义
add_compile_definitions(
    STM32F40_41xxx
    USE_STDPERIPH_DRIVER
    HSE_VALUE=8000000
)

# 头文件路径
set(INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/USER
    ${CMAKE_CURRENT_SOURCE_DIR}/CORE
    ${CMAKE_CURRENT_SOURCE_DIR}/FWLIB/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/SYSTEM/delay
    ${CMAKE_CURRENT_SOURCE_DIR}/SYSTEM/sys
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/delay
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/usart
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/exti
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/key
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/led
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/motor
    ${CMAKE_CURRENT_SOURCE_DIR}/BSP/redray
)

# 源文件
file(GLOB_RECURSE USER_SOURCES "USER/*.c")
file(GLOB_RECURSE FWLIB_SOURCES "FWLIB/src/*.c")
file(GLOB_RECURSE SYSTEM_SOURCES "SYSTEM/**/*.c")
file(GLOB_RECURSE BSP_SOURCES "BSP/**/*.c")

# 排除 STM32F407 不支持的外设 (FMC, LTDC, SAI, DMA2D 是 STM32F429 等高端型号才有的)
list(FILTER FWLIB_SOURCES EXCLUDE REGEX ".*stm32f4xx_fmc\\.c$")
list(FILTER FWLIB_SOURCES EXCLUDE REGEX ".*stm32f4xx_ltdc\\.c$")
list(FILTER FWLIB_SOURCES EXCLUDE REGEX ".*stm32f4xx_sai\\.c$")
list(FILTER FWLIB_SOURCES EXCLUDE REGEX ".*stm32f4xx_dma2d\\.c$")

# 启动文件
set(STARTUP_FILE ${CMAKE_CURRENT_SOURCE_DIR}/CORE/startup_stm32f40_41xxx.s)

# 所有源文件
set(SOURCES
    ${USER_SOURCES}
    ${FWLIB_SOURCES}
    ${SYSTEM_SOURCES}
    ${BSP_SOURCES}
    ${STARTUP_FILE}
)

# 可执行文件
add_executable(${PROJECT_NAME}.elf ${SOURCES})

# 包含目录
target_include_directories(${PROJECT_NAME}.elf PRIVATE ${INCLUDE_DIRS})

# 编译选项
target_compile_options(${PROJECT_NAME}.elf PRIVATE ${COMMON_FLAGS})

# 链接选项
target_link_options(${PROJECT_NAME}.elf PRIVATE
    ${CPU_PARAMETERS}
    -T${LINKER_SCRIPT}
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,-Map=${PROJECT_NAME}.map
    --specs=nano.specs
    -lc
    -lm
)

# 生成 HEX 和 BIN 文件
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} ${PROJECT_NAME}.elf || echo "Size command skipped"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Building ${PROJECT_NAME}.hex and ${PROJECT_NAME}.bin"
)

# 烧录目标 (使用 OpenOCD + JLink)
add_custom_target(flash
    COMMAND openocd -f ${CMAKE_CURRENT_SOURCE_DIR}/openocd.cfg -c "program ${PROJECT_NAME}.elf verify reset exit"
    DEPENDS ${PROJECT_NAME}.elf
    COMMENT "Flashing ${PROJECT_NAME}.elf using OpenOCD + JLink"
)

# 调试目标
add_custom_target(debug
    COMMAND openocd -f ${CMAKE_CURRENT_SOURCE_DIR}/openocd.cfg
    COMMENT "Starting OpenOCD debug server"
)
