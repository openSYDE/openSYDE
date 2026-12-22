//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Handle J1939 message data part of communication stack export
   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------
#ifndef C_OSCEXPORTCOMMSTACKJ1939MSGDATAPART_HPP
#define C_OSCEXPORTCOMMSTACKJ1939MSGDATAPART_HPP

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "stwtypes.hpp"

/* -- Namespace ----------------------------------------------------------------------------------------------------- */
namespace stw
{
namespace opensyde_core
{
/* -- Global Constants ---------------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

class C_OscExportCommStackJ1939MsgDataPart
{
public:
   C_OscExportCommStackJ1939MsgDataPart(const uint32_t ou32_MessageIndex, const uint32_t ou32_NonDlc8Counter);

   uint32_t GetMessageIndex(void) const;
   uint32_t GetNonDlc8Counter(void) const;

private:
   C_OscExportCommStackJ1939MsgDataPart();

   const uint32_t mu32_MessageIndex;
   const uint32_t mu32_NonDlc8Counter;
};

/* -- Extern Global Variables --------------------------------------------------------------------------------------- */
}
} //end of namespace

#endif
