//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Popup dialog for node variant selection
   \copyright   Copyright 2021 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------
#ifndef C_SDNODEVARIANTSELECTIONDIALOG_HPP
#define C_SDNODEVARIANTSELECTIONDIALOG_HPP

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include <list>
#include <QWidget>
#include "C_OgePopUpDialog.hpp"
#include "C_OscDeviceDefinition.hpp"

/* -- Namespace ----------------------------------------------------------------------------------------------------- */
namespace Ui
{
class C_SdNodeVariantSelectionDialog;
}

namespace stw
{
namespace opensyde_gui
{
/* -- Global Constants ---------------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

class C_SdNodeVariantSelectionDialog :
   public QWidget
{
   Q_OBJECT

public:
   explicit C_SdNodeVariantSelectionDialog(stw::opensyde_gui_elements::C_OgePopUpDialog & orc_Parent,
                                           const QString & orc_DeviceName,
                                           const std::vector<const stw::opensyde_core::C_OscDeviceDefinition *> & orc_NodeVariants);
   ~C_SdNodeVariantSelectionDialog(void) override;

   void InitStaticNames(void) const;
   int32_t GetSelectedVariant(void) const;

protected:
   void keyPressEvent(QKeyEvent * const opc_KeyEvent) override;

private:
   Ui::C_SdNodeVariantSelectionDialog * mpc_Ui;
   //lint -e{1725} Only problematic if copy or assignment is allowed
   stw::opensyde_gui_elements::C_OgePopUpDialog & mrc_ParentDialog;
   const QString mc_DeviceName;
   QStringList mc_NodeVariantDescriptions; // list of variant descriptions, same order like in combobox

   void m_OkClicked(void);
   void m_CancelClicked(void);

   void m_InitComboBox(const std::vector<const stw::opensyde_core::C_OscDeviceDefinition *> & orc_NodeVariants);
   void m_ComboBoxIndexChanged(const int32_t os32_Index);

   //Avoid call
   C_SdNodeVariantSelectionDialog(const C_SdNodeVariantSelectionDialog &);
   C_SdNodeVariantSelectionDialog & operator =(const C_SdNodeVariantSelectionDialog &) &;
};

/* -- Extern Global Variables --------------------------------------------------------------------------------------- */
}
} //end of namespace

#endif
