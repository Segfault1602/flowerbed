add_executable(fdn_test fdn_test.cpp)

target_sources(fdn_test PRIVATE
    ../src/array_math.cpp
    ../src/delay.cpp
    ../include/allocator.hpp
    ../include/audio_buffer.hpp
    ../include/delay.hpp
    ../include/delaybank.hpp
    ../include/fdn.hpp
    ../include/matrix_math.hpp
    ../include/parallel_gains.hpp
    ../include/array_math.hpp)

target_include_directories(fdn_test PRIVATE ../include)
target_compile_features(fdn_test PRIVATE cxx_std_23)
target_compile_options(fdn_test PRIVATE -fsanitize=address)
target_link_options(fdn_test PRIVATE -fsanitize=address)