cmake_minimum_required(VERSION 3.25 FATAL_ERROR)

project(score_addon_puara LANGUAGES CXX)

# Max/MSP externals link the static CRT (/MT) on Windows, as the official
# max-sdk-base requires. Set it for the whole addon -- before Avendish and the
# object library are created -- so every target shares one runtime; mixing /MT
# and /MD trips MSVC with LNK2038.
#
# CMAKE_MSVC_RUNTIME_LIBRARY only takes effect when policy CMP0091 is NEW, which
# is only the default from CMake 3.15 on: under the previous 3.13 minimum the
# setting was silently ignored and every target -- Max externals included --
# built /MD, which corrupts Max's heap at load. The 3.25 minimum above makes
# CMP0091 NEW so the /MT request is honoured.
#
# Only for the standalone build: inside a score build the Max backend is not
# emitted, and score links the dynamic CRT (/MD). Forcing /MT here would make
# score_addon_puara.lib mismatch the rest of score (LNK2038: MT_StaticRelease
# vs MD_DynamicRelease), so defer to score's runtime instead.
if(MSVC AND NOT TARGET score_lib_base)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# Use the Avendish the host (ossia score) provides; otherwise fetch it.
find_package(Avendish QUIET)
if(NOT Avendish_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    Avendish
    GIT_REPOSITORY "https://github.com/celtera/avendish"
    GIT_TAG e6b99f3d8ccfce3fad55833d14949af545bfc1c3)
  FetchContent_Populate(Avendish)
  list(APPEND CMAKE_PREFIX_PATH "${avendish_SOURCE_DIR}")
  find_package(Avendish REQUIRED)
endif()

set(PUARA_GESTURES_ENABLE_TESTING OFF)
set(PUARA_GESTURES_ENABLE_STANDALONE OFF)

# puara-gestures #includes <boost/...> (e.g. boost/circular_buffer.hpp via
# rollingminmax.h). Boost must reach every target that compiles puara-gestures,
# in BOTH build modes:
#   - score mode: ossia score already provides Boost headers on its include path.
#   - standalone / portability: the CI harness fetches a header-only Boost and
#     passes -DBOOST_ROOT=... -DBoost_NO_BOOST_CMAKE=ON, so find_package(Boost)
#     resolves it. The addon then attaches it to the base target, which the
#     unified Avendish API propagates to the objects and every back-end.
# We keep the vendored copy under 3rdparty/puara-gestures/3rdparty/boost as a
# fallback include path (do NOT delete it) so the build still works when no
# external Boost is provided.
find_package(Boost QUIET)

# A handful of objects (PowerBand, ERP, Correlation, PCA, Binarizer, Compass,
# VAMP, PowerBandEEG, statistics/vamp algorithms) need Eigen + xtensor. ossia
# score already provides those targets/headers; standalone does not, so fetch
# the same stack score uses (xtl -> xsimd -> xtensor, plus Eigen3) when absent.
# They are header-only, so this only costs a checkout, not a heavy build.
if(NOT TARGET Eigen3::Eigen OR NOT TARGET xtensor)
  include(FetchContent)
  set(FETCHCONTENT_QUIET OFF)
endif()

if(NOT TARGET Eigen3::Eigen)
  set(EIGEN_BUILD_DOC OFF CACHE BOOL "" FORCE)
  set(EIGEN_BUILD_TESTING OFF CACHE BOOL "" FORCE)
  set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(Eigen3
    GIT_REPOSITORY "https://gitlab.com/libeigen/eigen"
    GIT_TAG bc3b39870ecb690a623a3f49149a358b95c5781d
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(Eigen3)
endif()

if(NOT TARGET xtensor)
  FetchContent_Declare(xtl
    GIT_REPOSITORY "https://github.com/xtensor-stack/xtl"
    GIT_TAG c52350e283b98e5d69dbc50726925a1f8e16c57c
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(xtl)
  FetchContent_Declare(xsimd
    GIT_REPOSITORY "https://github.com/xtensor-stack/xsimd"
    GIT_TAG 6842624fc8adafd7168a999e7150b384411da448)
  FetchContent_MakeAvailable(xsimd)
  FetchContent_Declare(xtensor
    GIT_REPOSITORY "https://github.com/xtensor-stack/xtensor"
    GIT_TAG 18f6524829d8ac6399374f9ecbd21b959f75424d)
  FetchContent_MakeAvailable(xtensor)
endif()

# BioData / extras call add_library() with no STATIC/SHARED keyword, so their
# type follows BUILD_SHARED_LIBS. The score SDK build turns that ON, which made
# them DLLs on Windows -- and their classes have no dllexport, so the final
# score plugin failed to link (undefined Heart::* / SkinConductance::*). Force
# them STATIC so their symbols are always available to whatever links them.
set(_puara_prev_shared "${BUILD_SHARED_LIBS}")
set(BUILD_SHARED_LIBS OFF)
add_subdirectory(3rdparty/BioData SYSTEM)
add_subdirectory(3rdparty/extras SYSTEM)
set(BUILD_SHARED_LIBS "${_puara_prev_shared}")

# These static libs are linked into shared modules (pd / max / python / ...) in
# standalone mode, so they must be position-independent. They also use C++17
# features (std::optional, std::clamp) but declare their own project() with no
# standard, so they'd otherwise fall back to the compiler default -- which on
# MSVC is C++14 and breaks the build. Pin them to C++20 like the rest of the addon.
set_target_properties(BioData extras PROPERTIES
  POSITION_INDEPENDENT_CODE ON
  CXX_STANDARD 20
  CXX_STANDARD_REQUIRED ON)


# Standalone back-end set for every object. This is the data-processor preset
# MINUS example_host: puara's objects define a custom tick (has_tick<T> is true),
# which the pinned Avendish example_host binding can't drive (it calls the effect
# with an integral tick and static_asserts !has_tick). Every other object
# back-end builds fine. In a score build BACKENDS is ignored (score introspects
# the object), so this only affects standalone / portability.
set(PUARA_STANDALONE_BACKENDS
  dump ossia python pd max standalone wasm
  touchdesigner:CHOP_MESSAGE)

# The godot back-end produces a GDExtension. On Emscripten, godot-cpp's web
# template forces a threaded (--shared-memory) link, but the object TUs aren't
# built with -matomics/-mbulk-memory, so wasm-ld rejects them. Only emit the
# godot back-end off-Emscripten; the plain `wasm` back-end still covers the web
# portability surface.
if(NOT EMSCRIPTEN)
  list(APPEND PUARA_STANDALONE_BACKENDS godot:NODE)
endif()

avnd_addon_init(NAME score_addon_puara)

# Make Boost reach the objects + back-ends through the base target. Only in
# standalone: score already puts its own Boost on the global include path, and we
# must not shadow it with a possibly-different external one. In standalone the
# portability CI provides Boost via BOOST_ROOT; otherwise the vendored headers
# (attached as an include dir below) cover it.
if(NOT AVND_ADDON_SCORE AND Boost_FOUND)
  if(TARGET Boost::headers)
    target_link_libraries(score_addon_puara PUBLIC Boost::headers)
  elseif(TARGET Boost::boost)
    target_link_libraries(score_addon_puara PUBLIC Boost::boost)
  elseif(Boost_INCLUDE_DIRS)
    target_include_directories(score_addon_puara SYSTEM PUBLIC ${Boost_INCLUDE_DIRS})
  endif()
endif()

# Propagate Eigen + xtensor through the base target (objects + back-ends inherit
# it). Only attach in standalone: in score mode these headers are already on the
# global include path and the targets may carry score-specific settings.
if(NOT AVND_ADDON_SCORE)
  if(TARGET Eigen3::Eigen)
    target_link_libraries(score_addon_puara PUBLIC Eigen3::Eigen)
  endif()
  if(TARGET xtensor)
    target_link_libraries(score_addon_puara PUBLIC xtensor)
  endif()
endif()


target_sources(score_addon_puara
  PRIVATE

  3rdparty/puara-gestures/3rdparty/IMU_Sensor_Fusion/imu_orientation.h
  3rdparty/puara-gestures/3rdparty/IMU_Sensor_Fusion/imu_orientation.cpp

  3rdparty/puara-gestures/include/puara/descriptors/breath.h
  3rdparty/puara-gestures/include/puara/descriptors/brushRub.h
  3rdparty/puara-gestures/include/puara/descriptors/button.h
  3rdparty/puara-gestures/include/puara/descriptors/derivative.h
  3rdparty/puara-gestures/include/puara/descriptors/envelope.h
  3rdparty/puara-gestures/include/puara/descriptors/freefall.h
  3rdparty/puara-gestures/include/puara/descriptors/heading.h
  3rdparty/puara-gestures/include/puara/descriptors/impact.h
  3rdparty/puara-gestures/include/puara/descriptors/jab.h
  3rdparty/puara-gestures/include/puara/descriptors/multitouch.h
  3rdparty/puara-gestures/include/puara/descriptors/pointer.h
  3rdparty/puara-gestures/include/puara/descriptors/rhythm.h
  3rdparty/puara-gestures/include/puara/descriptors/ribbon.h
  3rdparty/puara-gestures/include/puara/descriptors/roll.h
  3rdparty/puara-gestures/include/puara/descriptors/segmenter.h
  3rdparty/puara-gestures/include/puara/descriptors/shake.h
  3rdparty/puara-gestures/include/puara/descriptors/simple_tilt_roll.h
  3rdparty/puara-gestures/include/puara/descriptors/spin.h
  3rdparty/puara-gestures/include/puara/descriptors/stillness.h
  3rdparty/puara-gestures/include/puara/descriptors/sweep.h
  3rdparty/puara-gestures/include/puara/descriptors/tilt.h
  3rdparty/puara-gestures/include/puara/descriptors/touchArrayGestureDetector.h

  3rdparty/puara-gestures/include/puara/utils/blobDetector.h
  3rdparty/puara-gestures/include/puara/utils/calibration.h
  3rdparty/puara-gestures/include/puara/utils/circularbuffer.h
  3rdparty/puara-gestures/include/puara/utils/leakyintegrator.h
  3rdparty/puara-gestures/include/puara/utils/maprange.h
  3rdparty/puara-gestures/include/puara/utils/rollingminmax.h
  3rdparty/puara-gestures/include/puara/utils/smooth.h
  3rdparty/puara-gestures/include/puara/utils/threshold.h
  3rdparty/puara-gestures/include/puara/utils/wrap.h

  3rdparty/puara-gestures/include/puara/structs.h
  3rdparty/puara-gestures/include/puara/gestures.h
  3rdparty/puara-gestures/include/puara/utils.h

  3rdparty/puara-gestures/src/puara_gestures.cpp

  Puara/gesture_process.hpp
  Puara/halp_utils.hpp
  3rdparty/extras/PeakDetector.h
  3rdparty/extras/PeakDetector.cpp
  3rdparty/extras/Normalizer.h
  3rdparty/extras/Normalizer.cpp
  3rdparty/extras/helpers.h
  3rdparty/extras/helpers.cpp
  3rdparty/extras/EMA.h
  3rdparty/extras/MinMaxScaler.h
  3rdparty/extras/MinMaxScaler.cpp
  3rdparty/extras/QuantileScaler.h
  3rdparty/extras/QuantileScaler.cpp
 
  Puara/vamp_algorithms.hpp
  Puara/statistics_algorithms.hpp
)
target_include_directories(score_addon_puara
  PUBLIC
  3rdparty/puara-gestures/include/
)

# IMU_Sensor_Fusion is included as <IMU_Sensor_Fusion/imu_orientation.h>, so its
# parent directory has to be on the include path. That parent also holds a
# complete vendored Boost, and exposing it means every <boost/...> these targets
# reach - including the ones they never asked for, pulled in through score's own
# headers - resolves there rather than to the Boost everything else is built
# against. Two Boost versions then meet in one link, sharing mangled names
# without sharing definitions, which is an ODR violation whatever it happens to
# do at link time. It bit as an undefined
# boost::asio::detail::winsock_init_base::startup once libossia moved to Boost
# 1.91 and began versioning Asio's symbols: score's Asio was namespaced, the
# vendored 1.86 had no such notion.
#
# So when an external Boost exists, expose IMU_Sensor_Fusion on its own, through
# a directory in the build tree that holds nothing else. The vendored tree stays
# where it is and still covers the case it was meant for - no external Boost at
# all - where it is the only Boost in the build and cannot shadow anything.
#
# Prepending the external Boost instead does not work: it is already on these
# targets as a SYSTEM directory, inherited from score, and -isystem paths are
# searched after -I ones, so it loses to the vendored directory no matter where
# it is declared.
if(Boost_INCLUDE_DIR)
  set(PUARA_IMU_INCLUDE_DIR "${CMAKE_CURRENT_BINARY_DIR}/puara-3rdparty-include")
  file(COPY
    "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/puara-gestures/3rdparty/IMU_Sensor_Fusion"
    DESTINATION "${PUARA_IMU_INCLUDE_DIR}")
  target_include_directories(score_addon_puara PUBLIC "${PUARA_IMU_INCLUDE_DIR}")
else()
  target_include_directories(score_addon_puara PUBLIC 3rdparty/puara-gestures/3rdparty/)
endif()

target_link_libraries(score_addon_puara PUBLIC BioData)

# Selects the clock of the timed gestures, see Puara/gesture_process.hpp.
if(AVND_ADDON_SCORE)
  target_compile_definitions(score_addon_puara PUBLIC PUARA_SCORE_CLOCK)
endif()

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_gesture
  CLASS GestureRecognizer
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/GestureRecognizer.hpp
    Puara/GestureRecognizer.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_powerband
  CLASS PowerBandAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/PowerBandAvnd.hpp
    Puara/PowerBandAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_erp_avnd
  CLASS ERPAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/ERPAvnd.hpp
    Puara/ERPAvnd.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_correlation_avnd
  CLASS CorrelationAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/CorrelationAvnd.hpp
    Puara/CorrelationAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_eda
  CLASS EdaRtFeatures
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/EdaRtFeatures.hpp
    Puara/EdaRtFeatures.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_heart
  CLASS BioData_Heart
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/BioDataHeart.hpp
    Puara/BioDataHeart.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_scaler
  CLASS Scaler
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Scaler.hpp
    Puara/Scaler.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_normalization
  CLASS Normalization
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Normalization.hpp
    Puara/Normalization.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME smoother
  CLASS Smoother
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Smoother.hpp
    Puara/Smoother.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_leaky_integrator
  CLASS LeakyIntegratorAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/LeakyIntegratorAvnd.hpp
    Puara/LeakyIntegratorAvnd.cpp)


avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_button_avnd
  CLASS ButtonAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/ButtonAvnd.hpp
    Puara/ButtonAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME walker_avnd
  CLASS WalkerAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/WalkerAvnd.hpp
    Puara/WalkerAvnd.cpp)


avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_skin_conductance
  CLASS BioData_Skin_Conductance
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/BioDataSkinConductance.hpp
    Puara/BioDataSkinConductance.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME ClusteringAvnd
  CLASS ClusteringAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/ClusteringAvnd.hpp
    Puara/ClusteringAvnd.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME vamp_avnd
  CLASS VAMPAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/VAMPAvnd.hpp
    Puara/VAMPAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_peak_detection
  CLASS PeakDetection
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/PeakDetection.hpp
    Puara/PeakDetection.cpp
    3rdparty/extras/PeakDetector.cpp
    3rdparty/extras/PeakDetector.h)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_rate_of_change
  CLASS RateOfChange
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/RateOfChange.hpp
    Puara/RateOfChange.cpp)


avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_roll
  CLASS Roll
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Roll.hpp
    Puara/Roll.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_tilt
  CLASS Tilt
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Tilt.hpp
    Puara/Tilt.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_jab_1d
  CLASS Jab1D_Avnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Jab.hpp
    Puara/Jab.cpp)



avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_binarizer
  CLASS Binarizer
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Binarizer.hpp
    Puara/Binarizer.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_avalanches_avnd
  CLASS AvalanchesAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/AvalanchesAvnd.hpp
    Puara/AvalanchesAvnd.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_jab_3d_avnd
  CLASS Jab3D_Avnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Jab3D_Avnd.hpp
    Puara/Jab3D_Avnd.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_compass_avnd
  CLASS CompassAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/CompassAvnd.hpp
    Puara/CompassAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME pca_avnd
  CLASS PCAAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/PCAAvnd.hpp
    Puara/PCAAvnd.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_powerband_eeg
  CLASS PowerBandEEGAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/PowerBandEEGAvnd.hpp
    Puara/PowerBandEEGAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_jab_2d_avnd
  CLASS Jab2D_Avnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Jab2D_Avnd.hpp
    Puara/Jab2D_Avnd.cpp)
avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_shake
  CLASS Shake
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
Puara/Shake.hpp
    Puara/Shake.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_sweep
  CLASS SweepAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/SweepAvnd.hpp
    Puara/SweepAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_breath
  CLASS BreathAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/BreathAvnd.hpp
    Puara/BreathAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_brush_rub
  CLASS BrushRubAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/BrushRubAvnd.hpp
    Puara/BrushRubAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_derivative
  CLASS DerivativeAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/DerivativeAvnd.hpp
    Puara/DerivativeAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_envelope
  CLASS EnvelopeAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/EnvelopeAvnd.hpp
    Puara/EnvelopeAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_freefall
  CLASS FreefallAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/FreefallAvnd.hpp
    Puara/FreefallAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_heading
  CLASS HeadingAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/HeadingAvnd.hpp
    Puara/HeadingAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_impact
  CLASS ImpactAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/ImpactAvnd.hpp
    Puara/ImpactAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_multitouch
  CLASS MultiTouchAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/MultiTouchAvnd.hpp
    Puara/MultiTouchAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_pointer
  CLASS PointerAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/PointerAvnd.hpp
    Puara/PointerAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_pointer_sphere
  CLASS PointerSphereAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/PointerSphereAvnd.hpp
    Puara/PointerSphereAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_pointer_plane
  CLASS PointerPlaneAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/PointerPlaneAvnd.hpp
    Puara/PointerPlaneAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_rhythm
  CLASS RhythmAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/RhythmAvnd.hpp
    Puara/RhythmAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_ribbon
  CLASS RibbonAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/RibbonAvnd.hpp
    Puara/RibbonAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_segmenter
  CLASS SegmenterAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/SegmenterAvnd.hpp
    Puara/SegmenterAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_spin
  CLASS SpinAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/SpinAvnd.hpp
    Puara/SpinAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_spin_3d
  CLASS Spin3DAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/Spin3DAvnd.hpp
    Puara/Spin3DAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_stillness
  CLASS StillnessAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/StillnessAvnd.hpp
    Puara/StillnessAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_tilt_roll
  CLASS TiltRollAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/TiltRollAvnd.hpp
    Puara/TiltRollAvnd.cpp)

avnd_addon_object(
  BASE score_addon_puara
  C_NAME puara_touch_array_avnd
  CLASS TouchArrayAvnd
  NAMESPACE puara_gestures::objects
  BACKENDS ${PUARA_STANDALONE_BACKENDS}
  SOURCES
    Puara/TouchArrayAvnd.hpp
    Puara/TouchArrayAvnd.cpp)

if(COMMAND score_register_license)
  score_register_license(puara-gestures URL "https://github.com/Puara/puara-gestures" FILES "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/puara-gestures/LICENSE")
  score_register_license(IMU_Sensor_Fusion FILES "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/puara-gestures/3rdparty/IMU_Sensor_Fusion/LICENSE.md")
  score_register_license(BioData URL "https://github.com/eringee/BioData"
    NOTICES "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/BioData/src/SkinConductance.h"
    FILES "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/BioData/LICENSE")
  score_register_license("BioData extras" NOTICES "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/extras/PeakDetector.h")
endif()

avnd_addon_finalize(NAME score_addon_puara UUID 049a40e0-01d9-4040-9d00-21f6931c3035 VERSION 1)
