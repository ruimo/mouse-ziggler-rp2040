cmake_minimum_required(VERSION 3.13)

# Generic RP2040 board definition. The program is tiny, so the Pico's
# 2 MB flash layout also runs on the 4 MB board. Boot stage 2 is chosen
# at configure time (see README) as the generic 03h variant so that
# clone boards with non-Winbond flash still boot.
set(PICO_BOARD pico CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(mouse_jiggler C CXX ASM)
set(CMAKE_C_STANDARD 11)

pico_sdk_init()

add_executable(mouse_jiggler
    main.c
    usb_descriptors.c
)

target_include_directories(mouse_jiggler PRIVATE ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(mouse_jiggler
    pico_stdlib
    pico_unique_id
    hardware_gpio
    tinyusb_device
    tinyusb_board
)

# No stdio over USB: the device must present as a mouse and nothing else.
pico_enable_stdio_usb(mouse_jiggler 0)
pico_enable_stdio_uart(mouse_jiggler 0)

pico_add_extra_outputs(mouse_jiggler)
