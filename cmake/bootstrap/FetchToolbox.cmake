CPMAddPackage(
    NAME Toolbox
    GIT_REPOSITORY https://github.com/Dany02sw/Toolbox.git
    GIT_TAG v0.5.3
)
list(APPEND CMAKE_MODULE_PATH "${Toolbox_SOURCE_DIR}/cmake")