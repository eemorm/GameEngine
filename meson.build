project( # initialize project
    'GameEngine', # name of project
    'cpp', # language
    'c', # glad is written in c
    version: '0.1.0', # project version
    default_options: [  
        'cpp_std=c++20', # language version
        'warning_level=3', # how much can ts warn me about my trash code
    ]
)

glfw = dependency('glfw3') # find glfw dependency
opengl = dependency('appleframeworks', modules : ['OpenGL']) # open gl dependency but its apple?

glad = static_library( # build glad as a static library
    'glad', # name of lib
    'glad/src/gl.c', # source files
    include_directories : include_directories('glad/include') # include directories - header files
)

executable( # make executable
    'GameEngine', # executable name
    'src/main.cpp', # include cpp files
    link_with : glad, # link this because we compiled the library ourselves
    dependencies :  [glfw, opengl], # not linked because we only need to know them
    include_directories : include_directories('glad/include') # dont forget to include
)