//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Custom properties check box (small) without margin
   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------
#ifndef C_OGECHXPROPERTIESSMALLNOMARGIN_HPP
#define C_OGECHXPROPERTIESSMALLNOMARGIN_HPP

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "C_OgeChxProperties.hpp"

/* -- Namespace ----------------------------------------------------------------------------------------------------- */
namespace stw
{
namespace opensyde_gui_elements
{
/* -- Global Constants ---------------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

class C_OgeChxPropertiesSmallNoMargin :
   public C_OgeChxProperties
{
   Q_OBJECT

public:
   explicit C_OgeChxPropertiesSmallNoMargin(QWidget * const opc_Parent = NULL);
};

/* -- Extern Global Variables --------------------------------------------------------------------------------------- */
}
} //end of namespace

#endif
