cmake_minimum_required(VERSION 3.10)
project(EigenDemo)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 解决Eigen 3.4中std::unary_negate/std::binary_negate在C++17下的弃用警告
add_compile_options(-Wno-deprecated-declarations)

# 设置Eigen头文件路径
set(EIGEN_INCLUDE_DIR C:/eigen)

# 添加可执行文件
add_executable(eigen_demo main.cpp)

# 包含Eigen头文件目录
target_include_directories(eigen_demo PRIVATE ${EIGEN_INCLUDE_DIR})
