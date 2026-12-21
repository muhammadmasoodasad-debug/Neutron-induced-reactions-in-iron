#----------------------------------------------------------------------------
# Setup the project — B4e (Neutron simulation: Fe target + BPoly detector)
#
cmake_minimum_required(VERSION 3.16...3.27)
project(B4e)

#----------------------------------------------------------------------------
# Find Geant4 package, activating all available UI and Vis drivers
#
find_package(Geant4 REQUIRED ui_all vis_all)

#----------------------------------------------------------------------------
# Setup Geant4 include directories and compile definitions
#
include(${Geant4_USE_FILE})

#----------------------------------------------------------------------------
# Locate sources and headers for this project
#
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Add the executable and link to Geant4 libraries
#
add_executable(exampleB4e exampleB4e.cc ${sources} ${headers})
target_include_directories(exampleB4e PRIVATE include)
target_link_libraries(exampleB4e PRIVATE ${Geant4_LIBRARIES})

#----------------------------------------------------------------------------
# Copy all scripts to the build directory
#
set(EXAMPLEB4E_SCRIPTS
  exampleB4e.out
  exampleB4e.in
  gui.mac
  init_vis.mac
  plotHisto.C
  plotNtuple.C
  run1.mac
  run2.mac
  vis.mac
  )

foreach(_script ${EXAMPLEB4E_SCRIPTS})
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    ${PROJECT_BINARY_DIR}/${_script}
    COPYONLY
    )
endforeach()

#----------------------------------------------------------------------------
# Install the executable to 'bin' directory under CMAKE_INSTALL_PREFIX
#
install(TARGETS exampleB4e DESTINATION bin)
