//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Handle and store J1939 SPN look up data
   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------
#ifndef C_CIEIMPORTDBCJ1939SPNLOOKUPDATA_HPP
#define C_CIEIMPORTDBCJ1939SPNLOOKUPDATA_HPP

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include <vector>

#include "C_OscCanSignal.hpp"

/* -- Namespace ----------------------------------------------------------------------------------------------------- */
namespace stw
{
namespace opensyde_gui_logic
{
/* -- Global Constants ---------------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

class C_CieImportDbcJ1939SpnLookUpData
{
public:
   static std::vector<C_CieImportDbcJ1939SpnLookUpData> h_GetAllKnownJ1939SpnLookUpData(void);
   uint32_t GetSuspectParameterNumber(void) const;
   stw::opensyde_core::C_OscCanSignal::E_J1939StringEncodingType GetJ1939StringEncodingType(void) const;

private:
   C_CieImportDbcJ1939SpnLookUpData();
   C_CieImportDbcJ1939SpnLookUpData(const uint32_t ou32_J1939SuspectParameterNumber,
                                    const stw::opensyde_core::C_OscCanSignal::E_J1939StringEncodingType oe_J1939StringEncodingType);

   uint32_t mu32_J1939SuspectParameterNumber;
   stw::opensyde_core::C_OscCanSignal::E_J1939StringEncodingType me_J1939StringEncodingType;
};

/* -- Extern Global Variables --------------------------------------------------------------------------------------- */
}
} //end of namespace

#endif
