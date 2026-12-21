# REQUIRES is listed explicitly (rather than left for idf's automatic
# source-scan fallback) because that fallback textually greps main.cpp for
# #include lines without respecting #if guards - it would otherwise always
# pick up codec-helix/codec-sbc (only #included for idf >= 6.1,
# see main.cpp) regardless of IDF version.
set(MAIN_REQUIRES ESP32-A2DP)

# AAC/SBC external codecs need idf >= 6.1 (see main.cpp). The codec components
# must be required explicitly: ESP32-A2DP does not add them for idf 6.x.
if(IDF_VERSION_MAJOR GREATER 6 OR (IDF_VERSION_MAJOR EQUAL 6 AND IDF_VERSION_MINOR GREATER_EQUAL 1))
    list(APPEND MAIN_REQUIRES codec-sbc codec-helix)
endif()

idf_component_register(
    SRCS "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES ${MAIN_REQUIRES}
)
