#Primero creamos el archivo que utiliza CMake para ordenar todo lo necesario para la simulación


########################################################################################
##################################CREANDO EL PROJECTO ##################################
########################################################################################

#Indicar la versión mínima necesaria
cmake_minimum_required(VERSION 2.6 FATAL_ERROR) 

#Asignar un nombre a la simulación
project(CherenkovSimulation)

########################################################################################
##################################INCLUYENDO PAQUETES###################################
########################################################################################

#Debe encontrar Geant4 asignado al correr Geant4.sh
#Interfaz de usuario: ui_all
#visualización: vis_all 
find_package(Geant4 REQUIRED ui_all vis_all)

#Incluir los paquetes en cargados en Geant4.sh
include(${Geant4_USE_FILE})

########################################################################################
##################################PARA COMPILAR#########################################
########################################################################################

#les indicamos donde compilar los archivos .cc, .hh, .mac especificamente donde esta este archivo
file(GLOB sources ${PROJECT_SOURCE_DIR}/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/*.hh)

file(GLOB MACRO_FILES "*.mac")

file(COPY ${MACRO_FILES} DESTINATION ${PROJECT_BINARY_DIR})

file(GLOB DATA_FILES "*.dat")

file(COPY ${DATA_FILES} DESTINATION ${PROJECT_BINARY_DIR})

########################################################################################
##################################CREAR EJECUTABLE######################################
########################################################################################

#Le indicamos en order, el nombre del ejectable a crear y el nombre del código principal
add_executable(muon_detector sim.cc ${sources} ${headers})

########################################################################################
##################################Manejar errores#######################################
########################################################################################

#Por si no encuentra algunas librerias las vinculamos donde están todos los .cc .hh
target_link_libraries(muon_detector ${Geant4_LIBRARIES})

# Crear un nombre de proyecto personalizado para 'make'
add_custom_target(Simulation Depends muon_detector)
