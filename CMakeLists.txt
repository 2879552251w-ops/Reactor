cmake_minimum_required(VERSION 3.10)
project(Reactor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -pthread)

include_directories(${CMAKE_SOURCE_DIR}/include)
file(GLOB_RECURSE REACTOR_SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)

# 生成动态库
add_library(reactor SHARED ${REACTOR_SOURCES} )
target_link_libraries(reactor pthread)

# 可执行测试程序
add_executable(reactor_demo reactor.cpp)
target_link_libraries(reactor_demo reactor pthread)

# 设置构建输出路径
set_target_properties(reactor PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib"
)
set_target_properties(reactor_demo PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)

# 安装规则（关键部分）
install(TARGETS reactor
    LIBRARY DESTINATION /usr/local/lib
)
install(DIRECTORY include/ 
    DESTINATION /usr/local/include
)

install(TARGETS reactor_demo
    RUNTIME DESTINATION /usr/local/bin
)

#set_target_properties(reactor_demo PROPERTIES  #配置RPATH的话就不用修改ldconfig，不过改了ldconfig就一劳永逸了
#   INSTALL_RPATH "/usr/local/lib"
#)

