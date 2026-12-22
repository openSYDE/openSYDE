//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Popup dialog for node variant selection

   Let the user select a variant type for the node-to-be.

   \copyright   Copyright 2021 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "precomp_headers.hpp"

#include "stwtypes.hpp"
#include "TglUtils.hpp"
#include "C_GtGetText.hpp"
#include "C_SdNodeVariantSelectionDialog.hpp"
#include "ui_C_SdNodeVariantSelectionDialog.h"

/* -- Used Namespaces ----------------------------------------------------------------------------------------------- */
using namespace stw::opensyde_core;
using namespace stw::opensyde_gui;
using namespace stw::opensyde_gui_logic;
using namespace stw::opensyde_gui_elements;

/* -- Module Global Constants --------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

/* -- Global Variables ---------------------------------------------------------------------------------------------- */

/* -- Module Global Variables --------------------------------------------------------------------------------------- */

/* -- Module Global Function Prototypes ----------------------------------------------------------------------------- */

/* -- Implementation ------------------------------------------------------------------------------------------------ */

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Default constructor

   Set up GUI with all elements.

   \param[in,out]  orc_Parent                      Reference to parent
   \param[in]      orc_DeviceName                  Name of the device
   \param[in]      orc_NodeVariants                List of available node variants
*/
//----------------------------------------------------------------------------------------------------------------------
C_SdNodeVariantSelectionDialog::C_SdNodeVariantSelectionDialog(
   stw::opensyde_gui_elements::C_OgePopUpDialog & orc_Parent, const QString & orc_DeviceName,
   const std::vector<const C_OscDeviceDefinition *> & orc_NodeVariants) :
   QWidget(&orc_Parent),
   mpc_Ui(new Ui::C_SdNodeVariantSelectionDialog),
   mrc_ParentDialog(orc_Parent),
   mc_DeviceName(orc_DeviceName),
   mc_NodeVariantDescriptions()
{
   this->mpc_Ui->setupUi(this);

   InitStaticNames();

   this->m_InitComboBox(orc_NodeVariants);

   // register the widget for showing
   this->mrc_ParentDialog.SetWidget(this);

   connect(this->mpc_Ui->pc_CbxVariant, &QComboBox::currentIndexChanged,
           this, &C_SdNodeVariantSelectionDialog::m_ComboBoxIndexChanged);
   connect(this->mpc_Ui->pc_PushButtonOk, &QPushButton::clicked, this, &C_SdNodeVariantSelectionDialog::m_OkClicked);
   connect(this->mpc_Ui->pc_PushButtonCancel, &QPushButton::clicked,
           this, &C_SdNodeVariantSelectionDialog::m_CancelClicked);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Default destructor
*/
//----------------------------------------------------------------------------------------------------------------------
C_SdNodeVariantSelectionDialog::~C_SdNodeVariantSelectionDialog(void)
{
   delete this->mpc_Ui;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Initialize all displayed static names
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SdNodeVariantSelectionDialog::InitStaticNames(void) const
{
   this->mrc_ParentDialog.SetTitle(mc_DeviceName);
   this->mrc_ParentDialog.SetSubTitle(C_GtGetText::h_GetText("Select Device Variant"));
   this->mpc_Ui->pc_LabelHeading->setText(C_GtGetText::h_GetText("Device Variant"));

   this->mpc_Ui->pc_PushButtonCancel->setText(C_GtGetText::h_GetText("Cancel"));
   this->mpc_Ui->pc_PushButtonOk->setText(C_GtGetText::h_GetText("OK"));
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get selected variant name

   \return  Selected variant name
*/
//----------------------------------------------------------------------------------------------------------------------
int32_t stw::opensyde_gui::C_SdNodeVariantSelectionDialog::GetSelectedVariant(void) const
{
   return this->mpc_Ui->pc_CbxVariant->currentIndex();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Overwritten key press event slot

   Here: Handle specific enter key cases

   \param[in,out]  opc_KeyEvent  Event identification and information
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SdNodeVariantSelectionDialog::keyPressEvent(QKeyEvent * const opc_KeyEvent)
{
   bool q_CallOrg = true;

   //Handle all enter key cases manually
   if ((opc_KeyEvent->key() == static_cast<int32_t>(Qt::Key_Enter)) ||
       (opc_KeyEvent->key() == static_cast<int32_t>(Qt::Key_Return)))
   {
      if (((opc_KeyEvent->modifiers().testFlag(Qt::ControlModifier) == true) &&
           (opc_KeyEvent->modifiers().testFlag(Qt::AltModifier) == false)) &&
          (opc_KeyEvent->modifiers().testFlag(Qt::ShiftModifier) == false))
      {
         this->mrc_ParentDialog.accept();
      }
      else
      {
         q_CallOrg = false;
      }
   }
   if (q_CallOrg == true)
   {
      QWidget::keyPressEvent(opc_KeyEvent);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Slot of Ok button click
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SdNodeVariantSelectionDialog::m_OkClicked(void)
{
   this->mrc_ParentDialog.accept();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Slot of Cancel button click
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SdNodeVariantSelectionDialog::m_CancelClicked()
{
   this->mrc_ParentDialog.reject();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Fill combobox with all existing variants of the device
*/
//----------------------------------------------------------------------------------------------------------------------
void stw::opensyde_gui::C_SdNodeVariantSelectionDialog::m_InitComboBox(
   const std::vector<const C_OscDeviceDefinition *> & orc_NodeVariants)
{
   // Fill the combobox with all available node variants
   this->mpc_Ui->pc_CbxVariant->clear();
   for (const C_OscDeviceDefinition * const pc_Variant : orc_NodeVariants)
   {
      if (pc_Variant != NULL)
      {
         QString c_VariantDescription = pc_Variant->c_VariantDescription.c_str();
         if (pc_Variant->c_VariantDescription.IsEmpty() == true)
         {
            c_VariantDescription = C_GtGetText::h_GetText("No variant description available.");
         }

         this->mpc_Ui->pc_CbxVariant->addItem(pc_Variant->GetDeviceVariantName().c_str());
         this->mc_NodeVariantDescriptions.append(c_VariantDescription);
      }
   }

   this->mpc_Ui->pc_CbxVariant->setCurrentIndex(0);
   this->m_ComboBoxIndexChanged(0);
}

//----------------------------------------------------------------------------------------------------------------------
/*!
   \brief   Slot of combobox index change

   Show comment for the newly selected variant

   \param[in]  os32_Index   New combobox index
*/
//----------------------------------------------------------------------------------------------------------------------
void stw::opensyde_gui::C_SdNodeVariantSelectionDialog::m_ComboBoxIndexChanged(const int32_t os32_Index)
{
   if ((os32_Index >= 0) && (os32_Index < this->mc_NodeVariantDescriptions.size()))
   {
      this->mpc_Ui->pc_TebDescription->setText(this->mc_NodeVariantDescriptions.at(os32_Index));
   }
   else
   {
      this->mpc_Ui->pc_TebDescription->clear();
   }
}
