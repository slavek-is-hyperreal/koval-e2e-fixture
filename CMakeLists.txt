# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.16)
project(koval_e2e C)
add_executable(koval_e2e src/main.c src/kernel.c)
# on purpose without a fallback: an AVX-only CPU can run this kernel only if it was lowered
set_source_files_properties(src/kernel.c PROPERTIES COMPILE_OPTIONS "-mavx2")
install(TARGETS koval_e2e RUNTIME DESTINATION bin)
