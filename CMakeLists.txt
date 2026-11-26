
cmake_minimum_required(VERSION 3.19)

project(ArabiziAutocorrect LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(ArabiziAutocorrect
    main.cpp
    HashTable.cpp
    HashTable.h
    dictionary.txt
    DictionaryManager.h
    DictionaryManager.cpp
    SpellingVariations.h
    SpellingVariations.cpp
    TextChecker.h
    TextChecker.cpp
    SuggestionEngine.h
    SuggestionEngine.cpp
    AutocompleteEngine.h
    AutocompleteEngine.cpp
    sentences.txt
)
set_target_properties(ArabiziAutocorrect PROPERTIES
    WIN32_EXECUTABLE FALSE
)

target_link_libraries(ArabiziAutocorrect
    PRIVATE
        Qt::Core
)

install(TARGETS ArabiziAutocorrect
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
