//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Handle and store J1939 SPN look up data

   Handle and store J1939 SPN look up data

   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "precomp_headers.hpp"

#include "stwtypes.hpp"
#include "C_CieImportDbcJ1939SpnLookUpData.hpp"

/* -- Used Namespaces ----------------------------------------------------------------------------------------------- */
using namespace stw::opensyde_core;
using namespace stw::opensyde_gui_logic;

/* -- Module Global Constants --------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

/* -- Global Variables ---------------------------------------------------------------------------------------------- */

/* -- Module Global Variables --------------------------------------------------------------------------------------- */

/* -- Module Global Function Prototypes ----------------------------------------------------------------------------- */

/* -- Implementation ------------------------------------------------------------------------------------------------ */

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get all known j1939 spn look up data

   \return
   All known j1939 spn look up data
*/
//----------------------------------------------------------------------------------------------------------------------
std::vector<C_CieImportDbcJ1939SpnLookUpData> C_CieImportDbcJ1939SpnLookUpData::h_GetAllKnownJ1939SpnLookUpData()
{
   const std::vector<C_CieImportDbcJ1939SpnLookUpData> c_Retval = {
      C_CieImportDbcJ1939SpnLookUpData(7586, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(3615, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(8133, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(8134, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(1198, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(1202, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(162, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(163, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(21231, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(21232, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(21233, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(21234, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(21235, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(21236, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(21237, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(21238, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(10973, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10974, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10975, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10976, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10977, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10978, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10979, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10980, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10981, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10982, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10983, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10984, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10985, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10986, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10987, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10988, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10989, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10990, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10991, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10992, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10993, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10994, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10995, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10996, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10997, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10998, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(10999, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11000, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11001, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11002, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11003, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11004, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11005, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11006, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11007, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11008, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11009, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11010, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11011, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11012, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11013, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11014, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11015, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11016, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11017, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11018, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11019, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11020, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11021, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11022, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11023, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(11024, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(9189, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(9190, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(8288, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(6966, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(6369, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4935, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4936, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4937, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4938, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4939, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4940, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4941, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4942, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4943, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4944, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4945, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4946, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4947, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4948, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4949, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4950, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4951, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4254, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(3620, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(3074, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(3075, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(3076, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(509, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(2901, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(2902, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(2903, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(2904, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(4304, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(6714, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(11746, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(2806, C_OscCanSignal::eJ1939_STR_ENC_ASCII),
      C_CieImportDbcJ1939SpnLookUpData(1625, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(1626, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(234, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(586, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(587, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(588, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(233, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER),
      C_CieImportDbcJ1939SpnLookUpData(237, C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER)
   };

   return c_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get suspect parameter number

   \return
   Suspect parameter number
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_CieImportDbcJ1939SpnLookUpData::GetSuspectParameterNumber(void) const
{
   return this->mu32_J1939SuspectParameterNumber;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get J1939 string encoding type

   \return
   J1939 string encoding type
*/
//----------------------------------------------------------------------------------------------------------------------
C_OscCanSignal::E_J1939StringEncodingType C_CieImportDbcJ1939SpnLookUpData::GetJ1939StringEncodingType(void) const
{
   return this->me_J1939StringEncodingType;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Default constructor
*/
//----------------------------------------------------------------------------------------------------------------------
C_CieImportDbcJ1939SpnLookUpData::C_CieImportDbcJ1939SpnLookUpData() :
   mu32_J1939SuspectParameterNumber(0),
   me_J1939StringEncodingType(C_OscCanSignal::eJ1939_STR_ENC_ASCII)
{
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Default constructor

   \param[in]  ou32_J1939SuspectParameterNumber    J1939 suspect parameter number
   \param[in]  oe_J1939StringEncodingType          J1939 string encoding type
*/
//----------------------------------------------------------------------------------------------------------------------
C_CieImportDbcJ1939SpnLookUpData::C_CieImportDbcJ1939SpnLookUpData(const uint32_t ou32_J1939SuspectParameterNumber,
                                                                   const C_OscCanSignal::E_J1939StringEncodingType oe_J1939StringEncodingType)
   :
   mu32_J1939SuspectParameterNumber(ou32_J1939SuspectParameterNumber),
   me_J1939StringEncodingType(oe_J1939StringEncodingType)
{
}
