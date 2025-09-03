add_library(util string_util.cpp database_util.cpp)

target_include_directories(util PUBLIC ..)

target_link_libraries(util PRIVATE Qt5::Core Qt5::Sql Qt5::Widgets )
