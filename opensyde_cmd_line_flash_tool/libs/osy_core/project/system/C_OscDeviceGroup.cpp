//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Group of device descriptions (implementation)

   Group of device descriptions

   \copyright   Copyright 2016 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "precomp_headers.hpp"

#include "stwtypes.hpp"
#include "stwerrors.hpp"
#include "C_OscLoggingHandler.hpp"
#include "C_OscDeviceGroup.hpp"
#include "C_OscDeviceDefinitionFiler.hpp"
#include "TglFile.hpp"

/* -- Used Namespaces ----------------------------------------------------------------------------------------------- */

using namespace stw::opensyde_core;

using namespace stw::errors;
using namespace stw::scl;
using namespace stw::tgl;

/* -- Module Global Constants --------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

/* -- Global Variables ---------------------------------------------------------------------------------------------- */

/* -- Module Global Variables --------------------------------------------------------------------------------------- */

/* -- Module Global Function Prototypes ----------------------------------------------------------------------------- */

/* -- Implementation ------------------------------------------------------------------------------------------------ */

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Default constructor
*/
//----------------------------------------------------------------------------------------------------------------------
C_OscDeviceGroup::C_OscDeviceGroup(void)
{
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Search for device with specified name

   The returned pointer points to one of the device instances owned by this class.
   So the caller has to consider the lifetime of the used instance of this class when using
    the returned pointer.

   \param[in]   orc_Name               Searched device name
   \param[in]   orc_MainDeviceName     Main device name (empty if none exists)
   \param[in]   orc_DeviceVariantName  Device variant name
   \param[out]  oru32_SubDeviceIndex   Sub device index

   \return
   != NULL:   pointer to found device
   NULL:      define not found
*/
//----------------------------------------------------------------------------------------------------------------------
const C_OscDeviceDefinition * C_OscDeviceGroup::LookForDevice(const C_SclString & orc_Name,
                                                              const C_SclString & orc_MainDeviceName,
                                                              const C_SclString & orc_DeviceVariantName,
                                                              uint32_t & oru32_SubDeviceIndex) const
{
   const C_OscDeviceDefinition * pc_Device = NULL;

   for (uint32_t u32_ItDevice = 0U; (u32_ItDevice < this->mc_Devices.size()) && (pc_Device == NULL); ++u32_ItDevice)
   {
      if (orc_MainDeviceName.IsEmpty())
      {
         oru32_SubDeviceIndex = 0UL;
         if ((this->mc_Devices[u32_ItDevice].c_DeviceName == orc_Name) &&
             (this->mc_Devices[u32_ItDevice].c_VariantName == orc_DeviceVariantName))
         {
            pc_Device = &(this->mc_Devices[u32_ItDevice]);
         }
      }
      else
      {
         if ((this->mc_Devices[u32_ItDevice].c_DeviceName == orc_MainDeviceName) &&
             (this->mc_Devices[u32_ItDevice].c_VariantName == orc_DeviceVariantName))
         {
            for (uint32_t u32_ItSubDevice = 0U; u32_ItSubDevice < this->mc_Devices[u32_ItDevice].c_SubDevices.size();
                 ++u32_ItSubDevice)
            {
               const C_OscSubDeviceDefinition & rc_SubDeviceDefinition =
                  this->mc_Devices[u32_ItDevice].c_SubDevices[u32_ItSubDevice];
               if (rc_SubDeviceDefinition.c_SubDeviceName == orc_Name)
               {
                  pc_Device = &(this->mc_Devices[u32_ItDevice]);
                  oru32_SubDeviceIndex = u32_ItSubDevice;
               }
            }
         }
      }
   }
   return pc_Device;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Look for device variants

   \param[in]      orc_Name            Name
   \param[in,out]  orc_FoundVariants   Found variants
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscDeviceGroup::LookForDeviceVariants(const stw::scl::C_SclString & orc_Name,
                                             std::vector<const C_OscDeviceDefinition *> & orc_FoundVariants) const
{
   for (uint32_t u32_ItDevice = 0U; u32_ItDevice < this->mc_Devices.size(); ++u32_ItDevice)
   {
      if (this->mc_Devices[u32_ItDevice].c_DeviceName == orc_Name)
      {
         orc_FoundVariants.push_back(&(this->mc_Devices[u32_ItDevice]));
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Check multiple device variants for device

   \param[in]      orc_Name         Name
   \param[in,out]  oru32_Counter    Counter

   \return
   Flags

   \retval   True    Multiple device variants found
   \retval   False   Zero or one device variants found
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_OscDeviceGroup::CheckMultipleDeviceVariantsForDevice(const stw::scl::C_SclString & orc_Name,
                                                            uint32_t & oru32_Counter) const
{
   bool q_Retval = false;

   for (uint32_t u32_ItDevice = 0U; (u32_ItDevice < this->mc_Devices.size()) && (q_Retval == false); ++u32_ItDevice)
   {
      if (this->mc_Devices[u32_ItDevice].c_DeviceName == orc_Name)
      {
         ++oru32_Counter;
         if (oru32_Counter > 1UL)
         {
            q_Retval = true;
         }
      }
   }
   return q_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Check if the device name and the device alias name already exist

   Pre check the new device with all existing devices in one device group.
   It compares the device name, the device alias name and the device path.
   If one of these is existing, the new device won't be added to the group.

   The device alias name can contain an empty string so it's checked if it's empty.
   If no, then it's compared with the alias name of the existing device, otherwise
   it's compared with the device name again. So the comparison of whether the alias
   name is the same as the device name could be executed twice.

   \param[in]  orc_DeviceName          Name of the device definition
   \param[in]  orc_DeviceNameAlias     Alias name of the device definition
   \param[in]  orc_DeviceVariantName   Device variant name
   \param[in]  orc_DevicePath          File path of the device definition

   \return
   false    Device isn't existing
   true     Device exists
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_OscDeviceGroup::PreCheckDevice(const C_SclString & orc_DeviceName, const C_SclString & orc_DeviceNameAlias,
                                      const C_SclString & orc_DeviceVariantName,
                                      const C_SclString & orc_DevicePath) const
{
   bool q_IsEqual = false;

   for (uint32_t u32_ItDevice = 0U; u32_ItDevice < this->mc_Devices.size(); ++u32_ItDevice)
   {
      const C_OscDeviceDefinition & rc_DeviceDefinition = this->mc_Devices[u32_ItDevice];

      if ((((orc_DeviceName == rc_DeviceDefinition.c_DeviceName) ||
            (orc_DeviceNameAlias == rc_DeviceDefinition.c_DeviceName) ||
            (orc_DeviceName == rc_DeviceDefinition.c_DeviceNameAlias) ||
            (orc_DeviceNameAlias == rc_DeviceDefinition.GetDisplayName())) &&
           (orc_DeviceVariantName == rc_DeviceDefinition.c_VariantName)) ||
          (orc_DevicePath.UpperCase() == rc_DeviceDefinition.c_FilePath.UpperCase()))
      {
         osc_write_log_warning("Device precheck", "Device \"" + orc_DeviceName +
                               "\" (alias \"" + orc_DeviceNameAlias +
                               "\", variant \"" + orc_DeviceVariantName +
                               "\") with path \"" + orc_DevicePath +
                               "\" already exists in the group \"" + this->mc_GroupName + "\". "
                               "Existing device: \"" + rc_DeviceDefinition.c_DeviceName +
                               "\" (alias \"" + rc_DeviceDefinition.c_DeviceNameAlias +
                               "\", variant \"" + rc_DeviceDefinition.c_VariantName +
                               "\") with path \"" + rc_DeviceDefinition.c_FilePath + "\".");
         q_IsEqual = true;
         break;
      }
   }
   return q_IsEqual;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Remove device from group at given index

   \param[in]  ou32_Index  Device index to remove
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscDeviceGroup::RemoveDevice(const uint32_t ou32_Index)
{
   if (ou32_Index < this->mc_Devices.size())
   {
      this->mc_Devices.erase(
         this->mc_Devices.begin() + static_cast<std::vector<C_OscDeviceDefinition>::difference_type>(ou32_Index));
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Load group listed in ini file

   Requires:
   Valid base path
   Valid group name

   \param[in,out]  orc_Ini       Ini to parse for device
   \param[in]      orc_BasePath  base path the relative device paths are relative to (with final "/" or "\")

   \return
   C_NO_ERR   group loaded
   C_RD_WR    could not load information
*/
//----------------------------------------------------------------------------------------------------------------------
int32_t C_OscDeviceGroup::LoadGroup(C_SclIniFile & orc_Ini, const C_SclString & orc_BasePath)
{
   C_SclString c_DevicePath;
   int32_t s32_NumDevices;
   int32_t s32_Return = C_NO_ERR;

   this->mc_Devices.clear();
   //Check number of devices in group
   s32_NumDevices = orc_Ini.ReadInteger(this->mc_GroupName, "DeviceCount", 0);
   if (s32_NumDevices > 0)
   {
      this->mc_Devices.reserve(s32_NumDevices);
      //Read in all devices in the list in order
      for (int32_t s32_ItDevice = 0; s32_ItDevice < s32_NumDevices; ++s32_ItDevice)
      {
         c_DevicePath = orc_Ini.ReadString(this->mc_GroupName, "Device" + C_SclString::IntToStr(s32_ItDevice + 1), "");
         if (c_DevicePath == "")
         {
            osc_write_log_error("Load device descriptions", "Empty name of \"Device" + C_SclString::IntToStr(
                                   s32_ItDevice + 1) + "\" in device group \"" + this->mc_GroupName + "\".");
            s32_Return = C_RD_WR;
         }
         else
         {
            const C_SclString c_FullDevicePath = h_GetFullDevicePathFromDeviceIniEntry(c_DevicePath, orc_BasePath);
            C_OscDeviceDefinition c_DeviceDefinition;

            if (C_OscDeviceDefinitionFiler::h_Load(c_DeviceDefinition, c_FullDevicePath) == C_NO_ERR)
            {
               // precheck device inside group
               if (PreCheckDevice(c_DeviceDefinition.c_DeviceName, c_DeviceDefinition.c_DeviceNameAlias,
                                  c_DeviceDefinition.c_VariantName, c_DeviceDefinition.c_FilePath) == false)
               {
                  this->mc_Devices.push_back(c_DeviceDefinition);
               }
               else
               {
                  osc_write_log_warning("Load device descriptions",
                                        "Device already exists in this group \"" + this->mc_GroupName +
                                        "\" and was not added again: \"" + c_DeviceDefinition.c_DeviceName +
                                        "\" (alias \"" + c_DeviceDefinition.c_DeviceNameAlias +
                                        "\", variant \"" + c_DeviceDefinition.c_VariantName +
                                        "\") with path \"" + c_DeviceDefinition.c_FilePath + "\".");
               }
            }
            else
            {
               osc_write_log_error("Load device descriptions", "Could not load \"" + c_FullDevicePath + "\"");
               s32_Return = C_RD_WR;
            }
         }
      }
   }
   return s32_Return;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Set group name

   \param[in]  orc_GroupName  New value
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscDeviceGroup::SetGroupName(const C_SclString & orc_GroupName)
{
   this->mc_GroupName = orc_GroupName;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get full device path from device ini entry

   \param[in]  orc_IniEntryPath  Ini entry path
   \param[in]  orc_BasePath      Base path

   \return
   Full device path from device ini entry
*/
//----------------------------------------------------------------------------------------------------------------------
C_SclString C_OscDeviceGroup::h_GetFullDevicePathFromDeviceIniEntry(const C_SclString & orc_IniEntryPath,
                                                                    const C_SclString & orc_BasePath)
{
   C_SclString c_FullDevicePath = orc_BasePath + orc_IniEntryPath;

   // Check first if device is stored relative to devices.ini
   if (TglFileExists(c_FullDevicePath) == 0)
   {
      c_FullDevicePath = orc_IniEntryPath;
   }
   return c_FullDevicePath;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Get group name

   \return
   group name
*/
//----------------------------------------------------------------------------------------------------------------------
C_SclString C_OscDeviceGroup::GetGroupName(void) const
{
   return mc_GroupName;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Get all devices

   \return
   copy of device definitions owned by this class
*/
//----------------------------------------------------------------------------------------------------------------------
const std::vector<stw::opensyde_core::C_OscDeviceDefinition> & C_OscDeviceGroup::GetDevices(void) const
{
   return mc_Devices;
}
