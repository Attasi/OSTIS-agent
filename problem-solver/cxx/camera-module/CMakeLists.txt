# Находим все исходные файлы модуля
file(GLOB SOURCES CONFIGURE_DEPENDS
    "*.cpp" "*.hpp"
    "agent/*.cpp" "agent/*.hpp"
    "keynodes/*.hpp"
)

# Создаём библиотеку модуля
add_library(camera-module SHARED ${SOURCES})

# Подключаем зависимости как в example-module
target_link_libraries(camera-module
    LINK_PUBLIC sc-machine::sc-memory
    LINK_PUBLIC sc-machine::sc-agents-common
    LINK_PUBLIC scl-machine::inference
    LINK_PUBLIC ps-common-lib::common-utils
)

# PUBLIC include директории
target_include_directories(camera-module
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

# Путь для библиотеки
set_target_properties(camera-module 
    PROPERTIES 
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/extensions
)

# ===== ТЕСТЫ =====
# Проверяем, есть ли тесты
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test")
    # Находим тестовые файлы
    file(GLOB TEST_SOURCES CONFIGURE_DEPENDS
        "test/*.cpp"
    )
    
    if(TEST_SOURCES)
        # Находим GTest (ВАЖНО!)
        find_package(GTest REQUIRED)
        include(GoogleTest)
        
        # Создаём исполняемый файл тестов
        add_executable(camera_module-tests ${TEST_SOURCES})
        
        # Подключаем зависимости
        target_link_libraries(camera_module-tests
            PRIVATE GTest::gtest_main
            PRIVATE camera-module
        )
        
        # Include директории для тестов
        target_include_directories(camera_module-tests
            PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
        )
        
        # Автоматически обнаруживаем тесты
        gtest_discover_tests(camera_module-tests
            WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/test
        )
    endif()
endif()
# =================