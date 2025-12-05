cmake_minimum_required (VERSION 3.8)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("QuizGs")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

file(GLOB_RECURSE SOURCES "/app/src/*.cpp")

add_executable(QuizGs ${SOURCES})

target_include_directories(QuizGs PRIVATE /app/src)

target_link_libraries(QuizGs -lboost_json -lboost_system -lboost_thread pthread -lssl -lcrypto)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET QuizGs PROPERTY CXX_STANDARD 23)
endif()
