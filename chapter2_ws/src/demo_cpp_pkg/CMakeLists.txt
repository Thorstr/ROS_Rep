cmake_minimum_required(VERSION 3.8)
project(demo_cpp_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

include_directories(include)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(cpp_node src/cpp_node.cpp)
add_executable(person_node src/person_node.cpp)
add_executable(learn_shared_ptr_node src/learn_shared_ptr.cpp)
add_executable(learn_lambda_node src/learn_lambda.cpp)
add_executable(learn_function_node src/learn_function.cpp)
add_executable(learn_thread_node src/learn_thread.cpp)

ament_target_dependencies(cpp_node rclcpp)
ament_target_dependencies(person_node rclcpp)
ament_target_dependencies(learn_shared_ptr_node rclcpp)
ament_target_dependencies(learn_lambda_node rclcpp)
ament_target_dependencies(learn_function_node rclcpp)
ament_target_dependencies(learn_thread_node rclcpp)

install(TARGETS cpp_node person_node learn_shared_ptr_node learn_lambda_node learn_function_node learn_thread_node DESTINATION lib/${PROJECT_NAME})

ament_package()
