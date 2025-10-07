cmake_minimum_required(VERSION 3.10)

# Název projektu
project(Semestralka CXX)

# Standard C++
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Cesty ke složkám
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(BIN_DIR ${CMAKE_SOURCE_DIR}/bin)

# Najdi všechny zdrojové .cpp soubory
file(GLOB SOURCES "${SRC_DIR}/*.cpp")

# Najdi všechny hlavičky (volitelné, jen aby byly vidět v IDE)
file(GLOB HEADERS "${INCLUDE_DIR}/*.h")

# Vytvoř spustitelný program
add_executable(semestralka ${SOURCES} ${HEADERS})

# Přidej cestu k hlavičkám
target_include_directories(semestralka PRIVATE ${INCLUDE_DIR})

# Nastav výstupní složku pro binárku
set_target_properties(semestralka PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${BIN_DIR}
)