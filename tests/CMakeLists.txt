add_executable(test_character_energy
    test_character_energy.cpp
    ../src/character.cpp
    ../src/map.cpp
)

target_include_directories(test_character_energy PRIVATE ../include)

target_link_libraries(test_character_energy PRIVATE raylib)

add_test(NAME character_energy COMMAND test_character_energy)


add_executable(test_character_lives
    test_character_lives.cpp
    ../src/character.cpp
    ../src/map.cpp
)

target_include_directories(test_character_lives PRIVATE ../include)

target_link_libraries(test_character_lives PRIVATE raylib)

add_test(NAME character_lives COMMAND test_character_lives)


add_executable(test_character_points
    test_character_points.cpp
    ../src/character.cpp
    ../src/map.cpp
)

target_include_directories(test_character_points PRIVATE ../include)

target_link_libraries(test_character_points PRIVATE raylib)

add_test(NAME character_points COMMAND test_character_points)
