cmake_minimum_required ( VERSION 3.10 )


project ( wish LANGUAGES C )

add_library ( opt src/opt.c )
target_include_directories ( opt PRIVATE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/opt> )

add_library ( shell src/shell/display.c
	src/shell/frame.c
)
target_include_directories ( shell PRIVATE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/shell> )
target_link_libraries ( shell PUBLIC ncurses )

add_executable ( ${PROJECT_NAME}
	src/main.c
	src/modes.c
	src/execute.c
	src/builtin.c
	src/menubar.c
	src/environment.c
	src/escape.c
)
target_include_directories ( ${PROJECT_NAME} PRIVATE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include> )
target_link_libraries ( ${PROJECT_NAME} opt shell )