//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Error information for loading a system definition

   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------
#ifndef C_OSCSYSTEMLOADERRORINFO_HPP
#define C_OSCSYSTEMLOADERRORINFO_HPP

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include <vector>

#include "C_SclString.hpp"
#include "C_SclStringList.hpp"

/* -- Namespace ----------------------------------------------------------------------------------------------------- */
namespace stw
{
namespace opensyde_core
{
/* -- Global Constants ---------------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

class C_OscSystemLoadErrorInfo
{
public:
   class C_MissingDevice
   {
   public:
      stw::scl::C_SclString c_DeviceType;
      stw::scl::C_SclString c_VariantType;
   };

   std::vector<C_MissingDevice> c_ErrorsMissingDevices; ///< Contains missing device types and variants if loading
                                                        // results in C_OVERFLOW
   stw::scl::C_SclStringList c_ErrorsDevDefCheck;       ///< Contains errors from device definition check
};

/* -- Extern Global Variables --------------------------------------------------------------------------------------- */
}
} //end of namespace

#endif
