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


add_executable(test_level_reset
    test_level_reset.cpp
    ../src/level_manager.cpp
)
target_link_libraries(test_level_reset PRIVATE raylib)


target_include_directories(test_level_reset PRIVATE ../include)

add_test(NAME level_reset COMMAND test_level_reset)


add_executable(test_enemy
    test_enemy.cpp
    ../src/enemy.cpp
    ../src/map.cpp
    ../src/character.cpp
    ../src/level_manager.cpp
)

target_include_directories(test_enemy PRIVATE ../include)

target_link_libraries(test_enemy PRIVATE raylib)

add_test(NAME enemy COMMAND test_enemy)

set_tests_properties(enemy PROPERTIES
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
