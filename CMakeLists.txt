cmake_minimum_required(VERSION 3.14)
project(LLMTracer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Fetch FTXUI
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
  GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Gather source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Define executable
add_executable(llm_tracer ${SOURCES})
target_link_libraries(llm_tracer PRIVATE ftxui::screen ftxui::dom ftxui::component)
