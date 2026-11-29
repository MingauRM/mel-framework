add_executable(MelFramework)
target_include_directories(MelFramework PRIVATE
    ${SOURCES}
    ${INCLUDES}
)

target_link_libraries(MelFramework PRIVATE
    Luau.Ast
    Luau.Compiler
    Luau.VM
    Luau.Common

    # interpreter
)

set_target_properties(MelFramework PROPERTIES OUTPUT_NAME mel)
target_sources(MelFramework PRIVATE
    main.cpp
    _RUNTIME.cpp
    _LUAU.cpp
    
    # file/lfilelib.cpp
    # signal/lsignallib.cpp
    # ltasklib.cpp
    # audio/laudiolib.cpp
)