add_library(PeggleAimProbe SHARED
    PeggleAimProbe.cpp
)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "PeggleAimProbe is only supported as a 32-bit DLL")
endif()

set_target_properties(PeggleAimProbe PROPERTIES
    PREFIX ""
)

if(MSVC)
    target_link_options(PeggleAimProbe PRIVATE /INCREMENTAL:NO /DEBUG /OPT:REF /OPT:ICF)
endif()
