//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Handle J1939 message data part of communication stack export

   Handle J1939 message data part of communication stack export

   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "precomp_headers.hpp"

#include "C_OscExportCommStackJ1939MsgDataPart.hpp"

/* -- Used Namespaces ----------------------------------------------------------------------------------------------- */
using namespace stw::opensyde_core;

/* -- Module Global Constants --------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

/* -- Global Variables ---------------------------------------------------------------------------------------------- */

/* -- Module Global Variables --------------------------------------------------------------------------------------- */

/* -- Module Global Function Prototypes ----------------------------------------------------------------------------- */

/* -- Implementation ------------------------------------------------------------------------------------------------ */

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Default constructor

   \param[in]  ou32_MessageIndex    Message index
   \param[in]  ou32_NonDlc8Counter  Non dlc8 counter
*/
//----------------------------------------------------------------------------------------------------------------------
C_OscExportCommStackJ1939MsgDataPart::C_OscExportCommStackJ1939MsgDataPart(const uint32_t ou32_MessageIndex,
                                                                           const uint32_t ou32_NonDlc8Counter) :
   mu32_MessageIndex(ou32_MessageIndex),
   mu32_NonDlc8Counter(ou32_NonDlc8Counter)
{
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get message index

   \return
   Message index
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_OscExportCommStackJ1939MsgDataPart::GetMessageIndex(void) const
{
   return mu32_MessageIndex;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get non dlc8 counter

   \return
   Non dlc8 counter
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_OscExportCommStackJ1939MsgDataPart::GetNonDlc8Counter(void) const
{
   return mu32_NonDlc8Counter;
}
