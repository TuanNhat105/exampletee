global-incdirs-y += include
srcs-y += minimal_evm_ta.cpp

# Enable C++17
cppflags-y += -std=c++17
cppflags-y += -fno-exceptions
cppflags-y += -fno-rtti
cppflags-y += -fno-threadsafe-statics
