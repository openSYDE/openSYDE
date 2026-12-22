# This file lists all openSYDE Core files and include paths.
# It can be included from the CMakeLists.txt file of an application.
# Some optional parts of the core can be skipped by setting options in the application CMakeLists.txt file before
#  including this file in order to keep build times low.
#  List of the groups (all but "COMMON_SOURCES" are skippable):
#     COMMON_SOURCES               basic infrastructure (also requires a target layer, e.g. for Windows or a
#                                                        corresponding implementation for e.g. Linux)
#     ZIPPING                      zip/unzip functionality
#     IMPORTS                      imports: EDS, DCF, RamView
#     CODE_GENERATION              source code generation
#     PROJECT_HANDLING             project handling (including all aspects of System Definition)
#     PARAM_SET                    parameter set handling (reading and writing syde_psi files)
#     PROTOCOL_DRIVERS_BASIC       communication protocol drivers basic update
#     PROTOCOL_DRIVERS_SYSTEM      communication protocol drivers system update
#     PROTOCOL_DRIVERS_MONITOR     communication protocol drivers monitor (openSYDE CAN Monitor basics)
#     PROTOCOL_DRIVERS_COMMON      communication protocol drivers common
#                                   (openSYDE, STW Flashloader, KEFEX, Data Dealer, Dispatcher interface)
#     PROTOCOL_LOGGING             protocol logging
#     X_CONFIG_GENERATION          X-App configuration generation functionality
#     X_CERTIFICATES_GENERATION    X-App certificate generation functionality
#     SYSTEM_PACKAGE_HANDLING      system package base functionality
#     WINDOWS_DRIVERS              windows target drivers: CAN and Ethernet dispatchers
#                                   (note: ws2_32 and Iphlpapi libraries also needed to be linked by application)
#     LINUX_DRIVERS                linux target drivers: CAN and Ethernet dispatchers
#     WINDOWS_TARGET               windows target glue layer (only either Windows or ...
#     LINUX_TARGET                 linux target glue layer    ... linux target glue layer can be used)
#     SECURITY                     security features like authentication, secure update, secure communication
#                                   (note: OpenSSL also needed to be provided by application)
#     SECURITY_CRYPTO_AGENT_UTILS  utility classes for the security crypto agent
#
# This CMakeLists.txt defined the library "opensyde_core" to be linked from the application.
# As the openSYDE core needs the "precomp_headers.hpp" that is placed with the application, the path
#  to that file needs to be set before this CMakeLists.txt is dragged in.
#
# Simplified example usage:
# <example>
# include_directories(
#    ../src
# )
# set(OPENSYDE_CORE_SKIP_ZIPPING 1)  #we do not want the zipping stuff
# add_subdirectory(../libs/opensyde_core ${CMAKE_BINARY_DIR}/opensyde_core)
# add_executable(my_application mymain.cpp)
# target_link_libraries(my_application
#   opensyde_core
# )
# </example>

# minimum 3.16 for precompiled headers
cmake_minimum_required(VERSION 3.16)
project("opensyde_core")

# --- Dependency checks ------------------------------------------------------------------------------------------------
# Some packages depend on others. To make life simpler for applications we drag in required other packages
#  even if "_SKIP_"ed.
if(NOT OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_COMMON)
   #We also need the security package (e.g. for routines for traffic encryption)
   if (OPENSYDE_CORE_SKIP_SECURITY)
      set(OPENSYDE_CORE_SKIP_SECURITY 0)
      message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_COMMON not set: forcing OPENSYDE_CORE_SKIP_SECURITY to 0")
   endif()
endif()

if(NOT OPENSYDE_CORE_SKIP_SECURITY)
   #We also need the zipping package
   if (OPENSYDE_CORE_SKIP_ZIPPING)
      set(OPENSYDE_CORE_SKIP_ZIPPING 0)
      message("OPENSYDE_CORE_SKIP_SECURITY not set: forcing OPENSYDE_CORE_SKIP_ZIPPING to 0")
   endif()
endif()

if (NOT OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_SYSTEM)
   #We also need the zipping package (for handling .syde_sup packages)
   if (OPENSYDE_CORE_SKIP_ZIPPING)
      set(OPENSYDE_CORE_SKIP_ZIPPING 0)
      message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_SYSTEM not set: forcing OPENSYDE_CORE_SKIP_ZIPPING to 0")
   endif()
endif()

if (NOT OPENSYDE_CORE_SKIP_WINDOWS_TARGET)
   if (NOT OPENSYDE_CORE_SKIP_LINUX_TARGET)
      set(OPENSYDE_CORE_SKIP_LINUX_TARGET 1)
      #We cannot have both Windows and Linux target layers at the same time. For now Windows wins. But the time will come ...
      message("OPENSYDE_CORE_SKIP_WINDOWS_TARGET and OPENSYDE_CORE_SKIP_LINUX_TARGET both not set: forcing OPENSYDE_CORE_SKIP_LINUX_TARGET to 1")
   endif()
endif()

if (NOT OPENSYDE_CORE_SKIP_WINDOWS_DRIVERS)
   if (NOT OPENSYDE_CORE_SKIP_LINUX_DRIVERS)
      set(OPENSYDE_CORE_SKIP_LINUX_DRIVERS 1)
      #We cannot have both Windows and Linux driverss at the same time. For now Windows wins. But the time will come ...
      message("OPENSYDE_CORE_SKIP_WINDOWS_DRIVERS and OPENSYDE_CORE_SKIP_LINUX_DRIVERS both not set: forcing OPENSYDE_CORE_SKIP_LINUX_DRIVERS to 1")
   endif()
endif()


# --- Project source files ---------------------------------------------------------------------------------------------
#basic infrastructure (also requires Windows target layer, or a corresponding implementation for e.g. Linux)
set(OPENSYDE_CORE_COMMON_SOURCES
   ${CMAKE_CURRENT_SOURCE_DIR}/precompiled_headers/precomp_headers.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/util/C_OscUtilBinaryHash.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/util/C_OscUtilChecksummedIniFile.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/util/C_OscUtils.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_string_resources/C_SclResourceStrings.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_string_resources/DLStrings.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/stwcompid/stwcompid.c
   ${CMAKE_CURRENT_SOURCE_DIR}/logging/C_OscLoggingHandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/md5/C_Md5Checksum.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclChecksums.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclDateTime.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclIniFile.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclString.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclStringList.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/C_OscXmlParser.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/C_OscXmlParserLog.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/C_OscChecksummedXml.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/tinyxml2/tinyxml2.cpp

   ${CMAKE_CURRENT_SOURCE_DIR}/util/C_OscUtilBinaryHash.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/util/C_OscUtilChecksummedIniFile.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/util/C_OscUtils.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/DiagLib_config.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_string_resources/C_SclResourceStrings.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_string_resources/DLStrings.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/stwcompid/stwcompid.h
   ${CMAKE_CURRENT_SOURCE_DIR}/logging/C_OscLoggingHandler.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/md5/C_Md5Checksum.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclChecksums.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclDateTime.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclIniFile.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclString.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclStringList.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/scl/C_SclDynamicArray.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/stwerrors/stwerrors.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/stwerrors/stwerrors.h
   ${CMAKE_CURRENT_SOURCE_DIR}/stwtypes/stwtypes.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/stwtypes/stwtypes.h
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/C_OscXmlParser.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/C_OscXmlParserLog.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/C_OscChecksummedXml.hpp
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/tinyxml2/tinyxml2.h
   ${CMAKE_CURRENT_SOURCE_DIR}/conf_file_handler/C_OscConfFileHandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/conf_file_handler/C_OscConfFileHandler.hpp
)

set(OPENSYDE_CORE_COMMON_INCLUDE_DIRECTORIES
   ${CMAKE_CURRENT_SOURCE_DIR}
   ${CMAKE_CURRENT_SOURCE_DIR}/conf_file_handler
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_string_resources
   ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/stwcompid
   ${CMAKE_CURRENT_SOURCE_DIR}/logging
   ${CMAKE_CURRENT_SOURCE_DIR}/md5
   ${CMAKE_CURRENT_SOURCE_DIR}/precompiled_headers
   ${CMAKE_CURRENT_SOURCE_DIR}/scl
   ${CMAKE_CURRENT_SOURCE_DIR}/stwerrors
   ${CMAKE_CURRENT_SOURCE_DIR}/stwtypes
   ${CMAKE_CURRENT_SOURCE_DIR}/util
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser
   ${CMAKE_CURRENT_SOURCE_DIR}/xml_parser/tinyxml2
)

# zip/unzip functionality
if(OPENSYDE_CORE_SKIP_ZIPPING)
   message("OPENSYDE_CORE_SKIP_ZIPPING detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_ZIPPING not detected ... dragging in package")

   set(OPENSYDE_CORE_ZIPPING_SOURCES

      ${CMAKE_CURRENT_SOURCE_DIR}/zip/C_OscZipData.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/zip/C_OscZipFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/miniz/miniz.c

      ${CMAKE_CURRENT_SOURCE_DIR}/zip/C_OscZipData.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/zip/C_OscZipFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/miniz/miniz.h
   )

   set(OPENSYDE_CORE_ZIPPING_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/miniz
      ${CMAKE_CURRENT_SOURCE_DIR}/zip
   )
endif()

# imports
if(OPENSYDE_CORE_SKIP_IMPORTS)
   message("OPENSYDE_CORE_SKIP_IMPORTS detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_IMPORTS not detected ... dragging in package")

   set(OPENSYDE_CORE_IMPORTS_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscImportEdsDcf.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscImportEdsDcf.hpp

      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscImportRamView.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscImportRamView.hpp
      #classes from legacy DiagLib are required to load KEFEX RAMView projects:
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXVariableLists.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXDATFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXDATFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXDEFProject.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXDEFProject.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXProjectOptions.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXProjectOptions.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXVariableBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXVariableBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXVariableListBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXVariableListBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXVariableLists.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex/CKFXVariableLists.hpp
   )

   set(OPENSYDE_CORE_IMPORTS_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/imports
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_kefex
   )

endif()

# source code generation
if(OPENSYDE_CORE_SKIP_CODE_GENERATION)
   message("OPENSYDE_CORE_SKIP_CODE_GENERATION detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_CODE_GENERATION not detected ... dragging in package")

   set(OPENSYDE_CORE_CODE_GENERATION_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCommunicationStack.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCommStackJ1939MsgDataPart.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCommunicationStackJ1939Part.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCanOpenConfig.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCanOpenInit.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportDataPool.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportHalc.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportNode.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportOsyInit.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportUti.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportParamSet.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCommunicationStack.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCommStackJ1939MsgDataPart.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCommunicationStackJ1939Part.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCanOpenConfig.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportCanOpenInit.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportDataPool.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportHalc.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportNode.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportOsyInit.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportUti.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation/C_OscExportParamSet.hpp
   )

   set(OPENSYDE_CORE_CODE_GENERATION_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/code_generation
   )
endif()


# project handling (Including all aspects of System Definition)
if(OPENSYDE_CORE_SKIP_PROJECT_HANDLING)
   message("OPENSYDE_CORE_SKIP_PROJECT_HANDLING detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_PROJECT_HANDLING not detected ... dragging in package")

   set(OPENSYDE_CORE_PROJECT_HANDLING_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfig.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigChannel.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigDomain.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigParameter.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigParameterStruct.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandalone.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandaloneChannel.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandaloneDomain.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandaloneFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/base/C_OscHalcDefBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDef.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelAvailability.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelDef.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelUseCase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelValues.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefContent.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefContentBitmaskItem.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefDomain.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefElement.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefStruct.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefStructFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/magician/C_OscHalcMagicianDatapoolListHandler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/magician/C_OscHalcMagicianGenerator.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/magician/C_OscHalcMagicianUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/C_OscProject.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/C_OscProjectFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscDeviceGroup.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscDeviceManager.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemBus.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemBusFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemDefinition.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemDefinitionFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemNameMaxCharLimitChangeReportItem.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemFilerUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemLoadErrorInfo.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscDeviceDefinition.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscDeviceDefinitionFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscDeviceDefinitionFilerV1.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscSupportedCanInterfaceFeatures.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscSubDeviceDefinition.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackage.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackageFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackageV2.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackageV2Filer.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscNodeDataPoolFilerV2.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscNodeFilerV2.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscSystemBusFilerV2.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscSystemDefinitionFilerV2.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNode.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeSquad.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeSquadFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeApplication.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeCodeExportSettings.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeComInterfaceSettings.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPool.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolContent.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolContentUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolDataSet.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolList.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElement.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElementId.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElementOptArrayId.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElementOptArrayOptValidId.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListId.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeOpenSydeServerSettings.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeProperties.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeStwFlashloaderSettings.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeCommFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolId.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessage.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessageUniqueId.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessageContainer.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessageIdentificationIndices.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanProtocol.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanSignal.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanInterfaceId.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerMappableSignal.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerDeviceInfo.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerInfo.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJob.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobProperties.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerDataElementReference.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobAdditionalTriggerProperties.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobAdditionalTriggerExpertMode.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/xapp/C_OscXappProperties.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/xapp/C_OscXappPropertiesFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewPc.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewData.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewNodeUpdate.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewNodeUpdateParamInfo.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscEdsDcfImportMessageGroup.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenObjectDictionary.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenEdsInfoBlock.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenEdsDeviceInfoBlock.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenEdsFileInfoBlock.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfig.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigChannel.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigDomain.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigParameter.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigParameterStruct.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/C_OscHalcConfigUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandalone.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandaloneChannel.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandaloneDomain.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone/C_OscHalcConfigStandaloneFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/base/C_OscHalcDefBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDef.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelAvailability.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelDef.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelUseCase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefChannelValues.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefContent.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefContentBitmaskItem.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefDomain.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefElement.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefStruct.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/C_OscHalcDefStructFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/magician/C_OscHalcMagicianDatapoolListHandler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/magician/C_OscHalcMagicianGenerator.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/magician/C_OscHalcMagicianUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/C_OscProject.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/C_OscProjectFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscDeviceGroup.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscDeviceManager.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemBus.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemBusFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemDefinition.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemDefinitionFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemNameMaxCharLimitChangeReportItem.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemFilerUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/C_OscSystemLoadErrorInfo.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscDeviceDefinition.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscDeviceDefinitionFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscDeviceDefinitionFilerV1.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscSupportedCanInterfaceFeatures.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition/C_OscSubDeviceDefinition.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackage.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackageFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackageV2.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package/C_OscTargetSupportPackageV2Filer.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscNodeDataPoolFilerV2.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscNodeFilerV2.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscSystemBusFilerV2.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2/C_OscSystemDefinitionFilerV2.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNode.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeSquad.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeSquadFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeApplication.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeCodeExportSettings.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolContentUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolId.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeComInterfaceSettings.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeCommFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPool.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolContent.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolDataSet.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolList.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElement.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElementId.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElementOptArrayId.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListElementOptArrayOptValidId.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeDataPoolListId.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeOpenSydeServerSettings.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeProperties.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/C_OscNodeStwFlashloaderSettings.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessage.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessageUniqueId.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessageContainer.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanMessageIdentificationIndices.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanProtocol.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanSignal.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/C_OscCanInterfaceId.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerMappableSignal.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerDeviceInfo.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerInfo.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open/C_OscCanOpenManagerFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJob.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobProperties.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerDataElementReference.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobAdditionalTriggerProperties.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger/C_OscDataLoggerJobAdditionalTriggerExpertMode.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/xapp/C_OscXappProperties.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/xapp/C_OscXappPropertiesFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewData.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewPc.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewNodeUpdate.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewNodeUpdateParamInfo.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view/C_OscViewFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscEdsDcfImportMessageGroup.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenObjectDictionary.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenEdsInfoBlock.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenEdsDeviceInfoBlock.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/imports/C_OscCanOpenEdsFileInfoBlock.hpp
   )

   set(OPENSYDE_CORE_PROJECT_HANDLING_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/imports
      ${CMAKE_CURRENT_SOURCE_DIR}/halc
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/configuration/standalone
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/definition/base
      ${CMAKE_CURRENT_SOURCE_DIR}/halc/magician
      ${CMAKE_CURRENT_SOURCE_DIR}/project
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/device_definition
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/FileLoadersV2
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/can/can_open
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/data_logger
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/node/xapp
      ${CMAKE_CURRENT_SOURCE_DIR}/project/system/target_support_package
      ${CMAKE_CURRENT_SOURCE_DIR}/project/view
   )
endif()

# param set handling (reading and writing syde_psi files)
if(OPENSYDE_CORE_SKIP_PARAM_SET)
   message("OPENSYDE_CORE_SKIP_PARAM_SET detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_PARAM_SET not detected ... dragging in package")

   set(OPENSYDE_CORE_PARAM_SET_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetDataPoolInfo.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetFilerBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetHandler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedData.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedDataPool.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedElement.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedFileInfoData.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedList.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedNode.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedNodeFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetRawEntry.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetRawNode.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetRawNodeFiler.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetDataPoolInfo.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetFilerBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetHandler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedData.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedDataPool.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedElement.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedFileInfoData.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedList.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedNode.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetInterpretedNodeFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetRawEntry.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetRawNode.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset/C_OscParamSetRawNodeFiler.hpp
   )

   set(OPENSYDE_CORE_PARAM_SET_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/paramset
   )
endif()

#communication protocol drivers basic update
if(OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_BASIC)
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_BASIC detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_BASIC not detected ... dragging in package")

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_BASIC_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/basic_update/C_OscBuSequences.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/device_config/C_OscDcBasicSequences.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/basic_update/C_OscBuSequences.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/device_config/C_OscDcBasicSequences.hpp
   )

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_BASIC_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/basic_update
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/device_config
   )
endif()

#communication protocol drivers common (openSYDE, STW Flashloader, KEFEX, Data Dealer, Dispatcher interface)
if(OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_COMMON)
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_COMMON detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_COMMON not detected ... dragging in package")

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_COMMON_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsyTpCan.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLHexFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLActions.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLECUInformation.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLFlashWrite.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLFlashWriteParameters.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLProtocol.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/hexfile/C_HexFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/dispatcher/C_CanBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/dispatcher/C_CanDispatcher.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsy.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolSerialNumber.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsyTpBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolSecuritySubLayer.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscHexFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscCanDispatcherOsyRouter.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscDiagProtocolBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscDiagProtocolOsy.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscFlashProtocolStwFlashloader.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsyTpIp.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscUpdateUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComFlashloaderInformation.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/device_config/C_OscDcDeviceInformation.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_pool/CDLReportEvents.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/dispatcher/stw_can.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsyTpCan.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLHexFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLActions.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLECUInformation.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLFlashWrite.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLFlashWriteParameters.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash/CXFLProtocol.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/hexfile/C_HexFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/dispatcher/C_OscIpDispatcher.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/dispatcher/C_CanBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/dispatcher/C_CanDispatcher.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsy.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolSerialNumber.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsyTpBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolSecuritySubLayer.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscHexFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscCanDispatcherOsyRouter.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscDiagProtocolBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscDiagProtocolOsy.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscFlashProtocolStwFlashloader.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscProtocolDriverOsyTpIp.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/C_OscUpdateUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComFlashloaderInformation.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/device_config/C_OscDcDeviceInformation.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_pool/CDLReportEvents.hpp
   )

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_COMMON_INCLUDE_DIRECTORIES
       ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher
       ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/dispatcher
       ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers
       ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication
       ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/device_config
       ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_stwflash
       ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/hexfile
       ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/dispatcher
       ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/dl_pool
   )
endif()

#communication protocol drivers system update
if(OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_SYSTEM)
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_SYSTEM detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_SYSTEM not detected ... dragging in package")

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_SYSTEM_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/system_update/C_OscSuSequences.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/system_update/C_OscSuSequencesNodeStates.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageV1.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageCreate.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageLoad.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupSignatureFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupDefinition.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupDefinitionFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupNodeDefinition.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupNodeDefinitionFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/C_OscDataDealer.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/C_OscDataDealerNvm.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/C_OscDataDealerNvmSafe.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverFlash.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverProtocol.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComSequencesBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComAutoSupport.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/routing/C_OscRoutingCalculation.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/routing/C_OscRoutingRoute.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/system_update/C_OscSuSequences.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/system_update/C_OscSuSequencesNodeStates.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageV1.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageCreate.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageLoad.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupServiceUpdatePackageBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupSignatureFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupDefinition.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupDefinitionFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupNodeDefinition.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package/C_OscSupNodeDefinitionFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/C_OscDataDealer.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/C_OscDataDealerNvm.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer/C_OscDataDealerNvmSafe.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverFlash.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverProtocol.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComSequencesBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComAutoSupport.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/routing/C_OscRoutingCalculation.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/routing/C_OscRoutingRoute.hpp
   )

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_SYSTEM_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/system_update
      ${CMAKE_CURRENT_SOURCE_DIR}/data_dealer
      ${CMAKE_CURRENT_SOURCE_DIR}/system_update_package
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/routing
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/system_update
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol
   )
endif()

#communication protocol drivers monitor (openSYDE CAN Monitor basics)
if(OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_MONITOR)
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_MONITOR detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_PROTOCOL_DRIVERS_MONITOR not detected ... dragging in package")

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_MONITOR_SOURCES
     ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverBase.cpp
     ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComAutoSupport.cpp
     ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComDriverBase.hpp
     ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComAutoSupport.hpp
   )

   set(OPENSYDE_CORE_PROTOCOL_DRIVERS_MONITOR_INCLUDE_DIRECTORIES
       ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication
   )
endif()

# protocol logging
if(OPENSYDE_CORE_SKIP_PROTOCOL_LOGGING)
   message("OPENSYDE_CORE_SKIP_PROTOCOL_LOGGING detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_PROTOCOL_LOGGING not detected ... dragging in package")

   set (OPENSYDE_CORE_PROTOCOL_LOGGING_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocol.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolCanOpen.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolGd.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolJ1939.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolKefex.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolL2.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolOpenSyde.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolShipIpIva.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolStwFf.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolXfl.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComLoggerProtocolOpenSyde.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComLoggerProtocols.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLogger.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerData.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerFileAsc.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerFileBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerOsySysDefConfig.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocol.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolCanOpen.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolGd.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolJ1939.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolKefex.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolL2.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolOpenSyde.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolShipIpIva.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolStwFf.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol/C_CanMonProtocolXfl.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/C_CanMonProtocolTarget.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComLoggerProtocolOpenSyde.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComLoggerProtocols.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLogger.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerData.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerFileAsc.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerFileBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/protocol_drivers/communication/C_OscComMessageLoggerOsySysDefConfig.hpp
   )
   set(OPENSYDE_CORE_PROTOCOL_LOGGING_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/cmonprotocol
   )
endif()

# optional: system package base functionality
if(OPENSYDE_CORE_SKIP_SYSTEM_PACKAGE_HANDLING)
   message("OPENSYDE_CORE_SKIP_SYSTEM_PACKAGE_HANDLING detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_SYSTEM_PACKAGE_HANDLING not detected ... dragging in package")

   set(OPENSYDE_CORE_SYSTEM_PACKAGE_HANDLING_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/system_package_handling/C_OscSpaServicePackageCreateUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_package_handling/C_OscSpaServicePackageLoadUtil.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/system_package_handling/C_OscSpaServicePackageCreateUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/system_package_handling/C_OscSpaServicePackageLoadUtil.hpp
   )

   set(OPENSYDE_CORE_SYSTEM_PACKAGE_HANDLING_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/system_package_handling
   )
endif()

# optional: X-App certificate generation functionality
if(OPENSYDE_CORE_SKIP_X_CERTIFICATES_GENERATION)
   message("OPENSYDE_CORE_SKIP_X_CERTIFICATES_GENERATION detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_X_CERTIFICATES_GENERATION not detected ... dragging in package")

   set(OPENSYDE_CORE_X_CERTIFICATES_GENERATION_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceManifest.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceManifestFiler.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceUpdatePackageParameters.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceCreate.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceLoad.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceManifest.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceManifestFiler.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceUpdatePackageParameters.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceCreate.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation/C_OscXceLoad.hpp
   )

   set(OPENSYDE_CORE_X_CERTIFICATES_GENERATION_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_certificates_package_generation
   )
endif()

# optional: x-config generation functionality
if(OPENSYDE_CORE_SKIP_X_CONFIG_GENERATION)
   message("OPENSYDE_CORE_SKIP_X_CONFIG_GENERATION detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_X_CONFIG_GENERATION not detected ... dragging in package")

   set(OPENSYDE_CORE_X_CONFIG_GENERATION_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoCreate.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoLoad.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoManifest.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoManifestFiler.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoCreate.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoLoad.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoManifest.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation/C_OscXcoManifestFiler.hpp
   )

   set(OPENSYDE_CORE_X_CONFIG_GENERATION_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/exports/x_config_generation
   )
endif()

# windows target drivers: CAN and Ethernet dispatchers
if(OPENSYDE_CORE_SKIP_WINDOWS_DRIVERS)
   message("OPENSYDE_CORE_SKIP_WINDOWS_DRIVERS detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_WINDOWS_DRIVERS not detected ... dragging in package")

   set (OPENSYDE_CORE_WINDOWS_DRIVERS_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_windows_stw_dlls/C_Can.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_windows_stw_dlls/C_CanDll.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_windows_win_sock/C_OscIpDispatcherWinSock.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_windows_stw_dlls/C_Can.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_windows_stw_dlls/C_CanDll.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_windows_win_sock/C_OscIpDispatcherWinSock.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_windows_win_sock/C_OscIpDispatcherImpl.hpp
   )

   set(OPENSYDE_CORE_WINDOWS_DRIVERS_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_windows_stw_dlls
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_windows_win_sock
   )
endif()

# linux target drivers: CAN and Ethernet dispatchers
if(OPENSYDE_CORE_SKIP_LINUX_DRIVERS)
   message("OPENSYDE_CORE_SKIP_LINUX_DRIVERS detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_LINUX_DRIVERS not detected ... dragging in package")

   set (OPENSYDE_CORE_LINUX_DRIVERS_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_linux_sock/C_OscIpDispatcherLinuxSock.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_linux_socket_can/C_Can.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_linux_sock/C_OscIpDispatcherLinuxSock.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_linux_socket_can/C_Can.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_linux_sock/C_OscIpDispatcherImpl.hpp
   )

   set(OPENSYDE_CORE_LINUX_DRIVERS_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/can_dispatcher/target_linux_socket_can
      ${CMAKE_CURRENT_SOURCE_DIR}/ip_dispatcher/target_linux_sock
   )
endif()

# windows target glue layer
if(OPENSYDE_CORE_SKIP_WINDOWS_TARGET)
   message("OPENSYDE_CORE_SKIP_WINDOWS_TARGET detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_WINDOWS_TARGET not detected ... dragging in package")

   set (OPENSYDE_CORE_TARGET_LAYER_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglTasks.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglTime.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglUtils.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglTasks.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglTime.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows/TglUtils.hpp
   )

   set(OPENSYDE_CORE_TARGET_LAYER_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_windows
   )
endif()

# windows target glue layer
if(OPENSYDE_CORE_SKIP_LINUX_TARGET)
   message("OPENSYDE_CORE_SKIP_LINUX_TARGET detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_LINUX_TARGET not detected ... dragging in package")

   set (OPENSYDE_CORE_TARGET_LAYER_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglTasks.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglTime.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglUtils.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglTasks.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglTime.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux/TglUtils.hpp
   )

   set(OPENSYDE_CORE_TARGET_LAYER_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/kefex_diaglib/tgl_linux
   )
endif()


# security features like authentication, secure update, secure communication
if(OPENSYDE_CORE_SKIP_SECURITY)
   message("OPENSYDE_CORE_SKIP_SECURITY detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_SECURITY not detected ... dragging in package")

   set (OPENSYDE_CORE_SECURITY_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPem.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemBase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemDatabase.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemKeyInfo.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemSecUpdate.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityAesCbc.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityAesFile.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityEcdsa.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityEcdhAes.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityRsa.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/aes/AES.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPem.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemBase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemDatabase.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemKeyInfo.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityPemSecUpdate.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityAesCbc.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityAesFile.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityEcdsa.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityEcdhAes.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/C_OscSecurityRsa.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/aes/AES.h
   )

   set(OPENSYDE_CORE_SECURITY_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/security
      ${CMAKE_CURRENT_SOURCE_DIR}/security/aes
   )
endif()

# security crypto agent utility feature
if(OPENSYDE_CORE_SKIP_SECURITY_CRYPTO_AGENT_UTILS)
   message("OPENSYDE_CORE_SKIP_SECURITY_CRYPTO_AGENT_UTILS detected ... skipping package")
else()
   message("OPENSYDE_CORE_SKIP_SECURITY_CRYPTO_AGENT_UTILS not detected ... dragging in package")

   set (OPENSYDE_CORE_SECURITY_CRYPTO_AGENT_UTILS_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/security/crypto_agent/C_OscCryptoAgentAccessUtil.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/crypto_agent/C_OscCryptoAgentSettings.cpp

      ${CMAKE_CURRENT_SOURCE_DIR}/security/crypto_agent/C_OscCryptoAgentAccessUtil.hpp
      ${CMAKE_CURRENT_SOURCE_DIR}/security/crypto_agent/C_OscCryptoAgentSettings.hpp
   )

   set(OPENSYDE_CORE_SECURITY_CRYPTO_AGENT_UTILS_INCLUDE_DIRECTORIES
      ${CMAKE_CURRENT_SOURCE_DIR}/security/crypto_agent
   )
endif()

# all sources
set(OPENSYDE_CORE_SOURCES
   ${OPENSYDE_CORE_COMMON_SOURCES}
   ${OPENSYDE_CORE_ZIPPING_SOURCES}
   ${OPENSYDE_CORE_IMPORTS_SOURCES}
   ${OPENSYDE_CORE_CODE_GENERATION_SOURCES}
   ${OPENSYDE_CORE_PROJECT_HANDLING_SOURCES}
   ${OPENSYDE_CORE_PARAM_SET_SOURCES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_BASIC_SOURCES}
   ${OPENSYDE_CORE_SYSTEM_PACKAGE_HANDLING_SOURCES}
   ${OPENSYDE_CORE_X_CERTIFICATES_GENERATION_SOURCES}
   ${OPENSYDE_CORE_X_CONFIG_GENERATION_SOURCES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_SYSTEM_SOURCES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_COMMON_SOURCES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_MONITOR_SOURCES}
   ${OPENSYDE_CORE_WINDOWS_DRIVERS_SOURCES}
   ${OPENSYDE_CORE_LINUX_DRIVERS_SOURCES}
   ${OPENSYDE_CORE_TARGET_LAYER_SOURCES}
   ${OPENSYDE_CORE_PROTOCOL_LOGGING_SOURCES}
   ${OPENSYDE_CORE_SECURITY_SOURCES}
   ${OPENSYDE_CORE_SECURITY_CRYPTO_AGENT_UTILS_SOURCES}
)

# all include directories
set(OPENSYDE_CORE_INCLUDE_DIRECTORIES
   ${OPENSYDE_CORE_COMMON_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_ZIPPING_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_IMPORTS_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_CODE_GENERATION_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_PROJECT_HANDLING_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_PARAM_SET_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_BASIC_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_SYSTEM_PACKAGE_HANDLING_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_X_CERTIFICATES_GENERATION_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_X_CONFIG_GENERATION_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_SYSTEM_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_COMMON_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_PROTOCOL_DRIVERS_MONITOR_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_WINDOWS_DRIVERS_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_LINUX_DRIVERS_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_TARGET_LAYER_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_PROTOCOL_LOGGING_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_SECURITY_INCLUDE_DIRECTORIES}
   ${OPENSYDE_CORE_SECURITY_CRYPTO_AGENT_UTILS_INCLUDE_DIRECTORIES}
)

#deactivate warnings for miniz due to external component; but only for GCC as the switch is compiler specific
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
   set_source_files_properties(
     ${CMAKE_CURRENT_SOURCE_DIR}/miniz/miniz.c
     PROPERTIES
     COMPILE_FLAGS "-w"
   )
endif()

# define library target including all sources
add_library(opensyde_core ${OPENSYDE_CORE_SOURCES})

# add all include directories to library target and make public
target_include_directories(opensyde_core PUBLIC ${OPENSYDE_CORE_INCLUDE_DIRECTORIES})

target_precompile_headers(opensyde_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/precompiled_headers/precomp_headers.hpp)
