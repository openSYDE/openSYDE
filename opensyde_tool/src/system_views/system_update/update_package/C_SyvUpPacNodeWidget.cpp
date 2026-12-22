//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Widget for one node in the update package

   \copyright   Copyright 2019 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "precomp_headers.hpp"

#include <QScrollBar>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QFileInfo>
#include <QTimer>

#include "C_SyvUpPacNodeWidget.hpp"
#include "ui_C_SyvUpPacNodeWidget.h"

#include "stwerrors.hpp"

#include "constants.hpp"
#include "TglUtils.hpp"
#include "C_GtGetText.hpp"
#include "C_OgeWiUtil.hpp"
#include "C_PuiSdHandler.hpp"
#include "C_PuiSvHandler.hpp"
#include "C_PuiProject.hpp"
#include "C_PuiUtil.hpp"
#include "C_ImpUtil.hpp"
#include "C_OgeWiCustomMessage.hpp"
#include "C_UsHandler.hpp"
#include "C_SyvUpPacSecurityCertificatePackageDialog.hpp"
#include "C_SyvUpPacSecurityOptionsPopUp.hpp"
#include "C_OscXceBase.hpp"
#include "C_OscXceUpdatePackageParameters.hpp"
#include "C_OscXceCreate.hpp"

/* -- Used Namespaces ----------------------------------------------------------------------------------------------- */
using namespace stw::errors;
using namespace stw::scl;
using namespace stw::opensyde_gui;
using namespace stw::opensyde_gui_logic;
using namespace stw::opensyde_gui_elements;
using namespace stw::opensyde_core;

/* -- Module Global Constants --------------------------------------------------------------------------------------- */
const int32_t C_SyvUpPacNodeWidget::mhs32_LAYOUT_THRESHOLD = 100; // Keep synced with update
// summary widget

/* -- Types --------------------------------------------------------------------------------------------------------- */

/* -- Global Variables ---------------------------------------------------------------------------------------------- */

/* -- Module Global Variables --------------------------------------------------------------------------------------- */

/* -- Module Global Function Prototypes ----------------------------------------------------------------------------- */

/* -- Implementation ------------------------------------------------------------------------------------------------ */

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Default constructor

   Set up GUI with all elements.

   \param[in]      ou32_ViewIndex         View index
   \param[in]      ou32_PositionNumber    Position number of node for showing
   \param[in]      ou32_NodeIndex         Node index
   \param[in]      orc_NodeName           Name of the node
   \param[in,out]  opc_Parent             Optional pointer to parent
*/
//----------------------------------------------------------------------------------------------------------------------
C_SyvUpPacNodeWidget::C_SyvUpPacNodeWidget(const uint32_t ou32_ViewIndex, const uint32_t ou32_PositionNumber,
                                           const uint32_t ou32_NodeIndex, const QString & orc_NodeName,
                                           QWidget * const opc_Parent) :
   QWidget(opc_Parent),
   mpc_Ui(new Ui::C_SyvUpPacNodeWidget),
   mu32_ViewIndex(ou32_ViewIndex),
   mu32_NodeIndex(ou32_NodeIndex),
   mc_NodeName(orc_NodeName),
   mq_FileBased(false),
   mq_NvmHalcBased(false),
   mq_StwFlashloader(false),
   mq_Connected(false),
   mq_EmptyOptionalSectionsVisible(true),
   mq_ShowAddSecurityButton(false),
   mu32_PositionNumber(ou32_PositionNumber),
   mu32_FilesUpdated(0U),
   me_StateSecureAuthentication(C_OscViewNodeUpdate::eST_SEC_NO_CHANGE),
   me_StateDebugger(C_OscViewNodeUpdate::eST_DEB_NO_CHANGE),
   me_StateTrafficEncryption(C_OscViewNodeUpdate::eST_TEN_NO_CHANGE),
   mpc_FilesWidget(NULL),
   mpc_FilesWidgetSeparator(NULL),
   mpc_SecurityMenu(NULL)
{
   this->mpc_Ui->setupUi(this);

   stw::opensyde_gui_logic::C_OgeWiUtil::h_ApplyStylesheetProperty(this->mpc_Ui->pc_FrameSepTop,
                                                                   "HasColor9Background", true);
   this->mpc_Ui->pc_ScrollAreaWidget->SetBackgroundColor(0);

   this->mpc_Ui->pc_LabelAuth->setText(C_GtGetText::h_GetText("Security UNKNOWN"));
   this->mpc_Ui->pc_LabelAuth->SetFontPixel(10);
   this->mpc_Ui->pc_LabelAuth->SetForegroundColor(0);
   this->mpc_Ui->pc_LabelAuth->SetBackgroundColor(9);
   this->mpc_Ui->pc_LabelAuth->setVisible(false);
   this->mpc_Ui->pc_LabelAuth->SetToolTipInformation(C_GtGetText::h_GetText("Authentication"),
                                                     C_GtGetText::h_GetText(
                                                        "Status of the security setting \"Authentication\"\n\n"
                                                        "ON:  Enable client authenticaiton of this node on next system update.\n"
                                                        "OFF: Disable client authenticaiton of this node on next system update."));

   this->mpc_Ui->pc_LabelDebugger->setText(C_GtGetText::h_GetText("Debugger UNKNOWN"));
   this->mpc_Ui->pc_LabelDebugger->SetFontPixel(10);
   this->mpc_Ui->pc_LabelDebugger->SetForegroundColor(0);
   this->mpc_Ui->pc_LabelDebugger->SetBackgroundColor(9);
   this->mpc_Ui->pc_LabelDebugger->setVisible(false);
   this->mpc_Ui->pc_LabelDebugger->SetToolTipInformation(C_GtGetText::h_GetText("Debugger"),
                                                         C_GtGetText::h_GetText(
                                                            "Status of the security setting \"Debugger\"\n\n"
                                                            "ON:  Enable debugger of this node on next system update.\n"
                                                            "OFF: Disable debugger of this node on next system update."));

   this->mpc_Ui->pc_LabelTrafficEncryption->setText(C_GtGetText::h_GetText("TrafficEncryption UNKNOWN"));
   this->mpc_Ui->pc_LabelTrafficEncryption->SetFontPixel(10);
   this->mpc_Ui->pc_LabelTrafficEncryption->SetForegroundColor(0);
   this->mpc_Ui->pc_LabelTrafficEncryption->SetBackgroundColor(9);
   this->mpc_Ui->pc_LabelTrafficEncryption->setVisible(false);
   this->mpc_Ui->pc_LabelTrafficEncryption->SetToolTipInformation(C_GtGetText::h_GetText("Traffic Encryption"),
                                                                  C_GtGetText::h_GetText(
                                                                     "Status of the security setting \"Traffic Encryption\"\n\n"
                                                                     "ON:  Enable client traffic encryption of this node on next system update.\n"
                                                                     "OFF: Disable client traffic encryption of this node on next system update."));

   this->m_UpdateTitle();

   this->m_Init();

   this->mpc_Ui->pc_PbAddSecurityPackage->SetSvg("://images/system_views/IconAddKey.svg",
                                                 "://images/system_views/IconAddKeyDisabled.svg");
   this->mpc_Ui->pc_PbAddSecurityPackage->setIconSize(QSize(20, 20));
   this->mpc_Ui->pc_PbAddSecurityPackage->setText("");

   //lint -e{1938}  static const is guaranteed preinitialized before main
   this->mpc_Ui->pc_WidgetTitle->SetColorReserved(mc_STYLE_GUIDE_COLOR_10);
   //lint -e{1938}  static const is guaranteed preinitialized before main
   this->mpc_Ui->pc_WidgetTitle->SetColorTooMuch(mc_STYLE_GUIDE_COLOR_10);
   //lint -e{1938}  static const is guaranteed preinitialized before main
   this->mpc_Ui->pc_WidgetTitle->SetColorFree(mc_STYLE_GUIDE_COLOR_0);

   this->mpc_Ui->pc_LabIconWarning->SetSvg("://images/system_views/IconWarning.svg");
   this->mpc_Ui->pc_LabIconWarning->SetToolTipInformation(
      C_GtGetText::h_GetText("Missing Files"),
      C_GtGetText::h_GetText("The Update Package for this node contains files that were not found."));
   this->mpc_Ui->pc_LabIconWarning->setVisible(false);

   this->mpc_Ui->pc_LabIconLock->SetSvg("://images/system_views/IconLockedGrey.svg");
   this->mpc_Ui->pc_LabIconLock->SetToolTipInformation(
      C_GtGetText::h_GetText("Update Package Locked"),
      C_GtGetText::h_GetText("Update Package cannot be configured while update mode is active."));
   this->mpc_Ui->pc_LabIconLock->setVisible(false);

   //Drag & drop of files
   this->setAcceptDrops(true);

   // restore sections expand/collapse from user settings
   const C_PuiSvData * const pc_View = C_PuiSvHandler::h_GetInstance()->GetView(this->mu32_ViewIndex);
   if (pc_View != NULL)
   {
      int32_t s32_ExpectedSections;
      QVector<bool> c_Flags = C_UsHandler::h_GetInstance()->GetProjSvSetupView(pc_View->GetName().c_str()).
                              GetSvNode(orc_NodeName).GetSectionsExpanded();

      s32_ExpectedSections = static_cast<int32_t>(this->mc_DatablockWidgets.size());
      if (this->mpc_FilesWidget != NULL)
      {
         ++s32_ExpectedSections;
      }

      if (c_Flags.size() == s32_ExpectedSections)
      {
         // The user settings still match, use it
         int32_t s32_DatablockCounter;

         for (s32_DatablockCounter = 0; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
         {
            this->mc_DatablockWidgets[s32_DatablockCounter]->Expand(c_Flags[s32_DatablockCounter]);
         }

         if (this->mpc_FilesWidget != NULL)
         {
            this->mpc_FilesWidget->Expand(c_Flags[c_Flags.size() - 1]);
         }
      }
   }

   // Start defaults to make delegate work properly ("drag-mode")
   this->mpc_Ui->pc_ScrollArea->setVisible(false);
   this->mpc_Ui->pc_WidgetTitle->setMinimumHeight(25);
   this->mpc_Ui->pc_FrameSepTop->setVisible(false);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Default destructor
*/
//----------------------------------------------------------------------------------------------------------------------
//lint -e{1540}  no memory leak because of the parent of mpc_FilesWidget & mpc_FilesWidgetSeparator and the Qt memory
// management
C_SyvUpPacNodeWidget::~C_SyvUpPacNodeWidget()
{
   // save user settings
   const C_PuiSvData * const pc_View = C_PuiSvHandler::h_GetInstance()->GetView(this->mu32_ViewIndex);

   if (pc_View != NULL)
   {
      QVector<bool> c_Flags;
      int32_t s32_DatablockCounter;

      c_Flags.resize(this->mc_DatablockWidgets.size());

      for (s32_DatablockCounter = 0; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
      {
         c_Flags[s32_DatablockCounter] = this->mc_DatablockWidgets[s32_DatablockCounter]->IsExpanded();
      }

      if (this->mpc_FilesWidget != NULL)
      {
         c_Flags.push_back(this->mpc_FilesWidget->IsExpanded());
      }

      C_UsHandler::h_GetInstance()->SetProjSvUpdateSectionsExpandedFlags(pc_View->GetName().c_str(), this->mc_NodeName,
                                                                         c_Flags);
   }

   delete this->mpc_Ui;
   delete this->mpc_SecurityMenu;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adapts the widget for the connected state
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetConnected(void)
{
   int32_t s32_DatablockCounter;

   this->mq_Connected = true;

   this->mpc_Ui->pc_LabIconLock->setVisible(true);
   this->mpc_Ui->pc_PbAddSecurityPackage->setVisible(false);

   // Reset progress bar
   this->mpc_Ui->pc_WidgetTitle->SetProgress(0U);

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->SetConnected();
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->SetConnected();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adapts the widget when the updated was started
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetUpdateStarted(void) const
{
   int32_t s32_DatablockCounter;
   bool q_ApplicationUpdateNecessary = false;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      //lint -e{514}  Using operator with a bool value was intended and is no accident
      q_ApplicationUpdateNecessary |= this->mc_DatablockWidgets[s32_DatablockCounter]->IsUpdateNecessary();
   }

   if (this->mpc_FilesWidget != NULL)
   {
      //lint -e{514}  Using operator with a bool value was intended and is no accident
      q_ApplicationUpdateNecessary |= this->mpc_FilesWidget->IsUpdateNecessary();
   }

   if (q_ApplicationUpdateNecessary == true)
   {
      // Reset progress bar
      this->mpc_Ui->pc_WidgetTitle->SetProgress(0U);
   }
   else
   {
      // No update necessary.
      this->mpc_Ui->pc_WidgetTitle->SetProgress(100U);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adapts the widget when the application update was started
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetUpdateApplicationStarted(void) const
{
   C_SyvUpPacSectionNodeWidget * const pc_List = this->m_GetNextListInUpdateOrder();

   tgl_assert(pc_List != NULL);
   if (pc_List != NULL)
   {
      pc_List->SetUpdateApplicationStarted();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adapts the widget when the updated was started
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetUpdateApplicationFinished(void)
{
   const uint32_t u32_FileCount = this->m_GetFileCount();
   // Call before increase
   C_SyvUpPacSectionNodeWidget * const pc_List = this->m_GetNextListInUpdateOrder();

   ++this->mu32_FilesUpdated;

   if (u32_FileCount > 0)
   {
      this->mpc_Ui->pc_WidgetTitle->SetProgress((this->mu32_FilesUpdated * 100U) / u32_FileCount);
   }
   else
   {
      this->mpc_Ui->pc_WidgetTitle->SetProgress(100U);
   }

   tgl_assert(pc_List != NULL);
   if (pc_List != NULL)
   {
      pc_List->SetUpdateApplicationFinished();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adapts the widget when the application update hat an error
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetUpdateApplicationError(void) const
{
   C_SyvUpPacSectionNodeWidget * const pc_List = this->m_GetNextListInUpdateOrder();

   tgl_assert(pc_List != NULL);
   if (pc_List != NULL)
   {
      pc_List->SetUpdateApplicationError();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adapts the widget when the entire update was finished
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetUpdateFinished(void) const
{
   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->SetUpdateFinished();
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->SetUpdateFinished();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Trigger device application information discard
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::DiscardApplicationStatus(void) const
{
   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->DiscardApplicationStatus();
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->DiscardApplicationStatus();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adapts the widget for the disconnected state

   Reset the application states
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetDisconnected(void)
{
   int32_t s32_DatablockCounter;

   this->mu32_FilesUpdated = 0U;
   this->SetProgress(0U);
   this->mq_Connected = false;

   this->mpc_Ui->pc_LabIconLock->setVisible(false);
   this->mpc_Ui->pc_PbAddSecurityPackage->setVisible(this->mq_ShowAddSecurityButton);

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->SetDisconnected();
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->SetDisconnected();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Update device information

   \param[in]  orc_DeviceInformation   Device info
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::UpdateDeviceInformation(const C_SyvUpDeviceInfo & orc_DeviceInformation) const
{
   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->UpdateDeviceInformation(orc_DeviceInformation);
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->UpdateDeviceInformation(orc_DeviceInformation);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Sets the current progress for showing for all applications

   \param[in]  ou32_Percentage   Percentage of progress
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetProgress(const uint32_t ou32_Percentage) const
{
   const uint32_t u32_FileCount = this->m_GetFileCount();

   if (u32_FileCount > 0U)
   {
      const uint32_t u32_FinishedNodesPercentage = (this->mu32_FilesUpdated * 100U) / u32_FileCount;
      this->mpc_Ui->pc_WidgetTitle->SetProgress(u32_FinishedNodesPercentage + (ou32_Percentage / u32_FileCount));
   }
   else
   {
      this->mpc_Ui->pc_WidgetTitle->SetProgress(0U);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Updates the position number

   \param[in]  ou32_PositionNumber  New position number
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::UpdatePositionNumber(const uint32_t ou32_PositionNumber)
{
   int32_t s32_DatablockCounter;

   this->mu32_PositionNumber = ou32_PositionNumber;
   this->m_UpdateTitle();

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->UpdatePositionNumber(this->mu32_PositionNumber);
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->UpdatePositionNumber(this->mu32_PositionNumber);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adds a new file for the file based file list, a parameter set file or a PEM file

   \param[in]  orc_File       New path
   \param[in]  oq_Paramset    Flag if file for update or paramset file
   \param[in]  oq_PemFile     Flag if file is a PEM file
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::AddNewFile(const QString & orc_File, const bool oq_Paramset, const bool oq_PemFile)
{
   // compare all data block and file based files
   if ((this->mpc_FilesWidget != NULL) &&
       (this->mq_StwFlashloader == false) &&
       ((this->mq_FileBased == true) || (oq_Paramset == true) || (oq_PemFile == true)) &&
       (this->m_CheckFileAlreadyContained(orc_File) == false))
   {
      this->mpc_FilesWidget->AddFile(orc_File);
      this->mpc_FilesWidget->Expand(true);

      // special case PEM file: ask user to update security flags
      if (oq_PemFile == true)
      {
         this->m_AskForAuthFlagAdaption();
      }
   }

   // special case security certificate package: warn user if there is more than one
   this->m_CheckForMultipleSecurityCertificatePackages(orc_File);

   // update visibility of optional sections
   this->UpdateSectionsVisibility();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Sets a new file for the application

   \param[in]  orc_File    New path
   \param[in]  opc_App     Application widget
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::AdaptFile(const QString & orc_File, C_SyvUpPacListNodeItemWidget * const opc_App)
{
   C_SyvUpPacSectionNodeWidget * const pc_Parent = m_GetAppParentList(opc_App);

   if (pc_Parent != NULL)
   {
      if (this->mq_FileBased == true)
      {
         // for file based nodes it is not allowed two add a file twice, independent of section where it gets added
         if (this->m_CheckFileAlreadyContained(orc_File) == false)
         {
            pc_Parent->AdaptFile(orc_File, opc_App);
         }
      }
      else
      {
         pc_Parent->AdaptFile(orc_File, opc_App);
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Revert the current application to the system definition default path

   Only for address based devices

   \param[in]  opc_App  Application widget
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::RevertFile(C_SyvUpPacListNodeItemWidget * const opc_App) const
{
   C_SyvUpPacSectionNodeWidget * const pc_Parent = m_GetAppParentList(opc_App);

   if (pc_Parent != NULL)
   {
      pc_Parent->RevertFile(opc_App);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Removes the current application

   Only for file based devices

   \param[in]  opc_App  Application widget
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::RemoveFile(C_SyvUpPacListNodeItemWidget * const opc_App) const
{
   C_SyvUpPacSectionNodeWidget * const pc_Parent = m_GetAppParentList(opc_App);

   if (pc_Parent != NULL)
   {
      pc_Parent->RemoveFile(opc_App);

      // update visibility of optional sections
      this->UpdateSectionsVisibility();
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Removes all application paths
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::RemoveAllFiles(void) const
{
   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->RemoveAllFiles();
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->RemoveAllFiles();
   }

   tgl_assert(C_PuiSvHandler::h_GetInstance()->ClearNodeUpdateInformationAsAppropriate(this->mu32_ViewIndex,
                                                                                       this->mu32_NodeIndex,
                                                                                       C_OscViewNodeUpdate::
                                                                                       eFTP_DATA_BLOCK) == C_NO_ERR);

   if (this->mq_FileBased == true)
   {
      tgl_assert(C_PuiSvHandler::h_GetInstance()->ClearNodeUpdateInformationAsAppropriate(this->mu32_ViewIndex,
                                                                                          this->mu32_NodeIndex,
                                                                                          C_OscViewNodeUpdate::
                                                                                          eFTP_FILE_BASED) == C_NO_ERR);
   }

   // update visibility of optional sections
   this->UpdateSectionsVisibility();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Prepares the update package node configuration

   \param[out]  orc_NodeConfig   Node configuration
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::PrepareExportConfig(C_SyvUpPacConfigNode & orc_NodeConfig) const
{
   int32_t s32_DatablockCounter;

   orc_NodeConfig.c_Name = this->mc_NodeName;
   orc_NodeConfig.c_DeviceType = this->mc_DeviceType;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->PrepareExportConfig(orc_NodeConfig);
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->PrepareExportConfig(orc_NodeConfig);
   }

   // security states
   orc_NodeConfig.e_StateSecureAuthentication = this->me_StateSecureAuthentication;
   orc_NodeConfig.e_StateDebugger = this->me_StateDebugger;
   orc_NodeConfig.e_StateTrafficEncryption = this->me_StateTrafficEncryption;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Loads all matching configurations for this node of the import configuration

   \param[out]  orc_Config    Import configuration
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::LoadImportConfig(const C_SyvUpPacConfig & orc_Config)
{
   int32_t s32_DatablockCounter;
   uint32_t u32_ConfigCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      this->mc_DatablockWidgets[s32_DatablockCounter]->LoadImportConfig(orc_Config);
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->LoadImportConfig(orc_Config);
   }

   // security settings
   for (u32_ConfigCounter = 0; u32_ConfigCounter < orc_Config.c_NodeConfigs.size(); ++u32_ConfigCounter)
   {
      // Search the matching configuration
      if ((orc_Config.c_NodeConfigs[u32_ConfigCounter].c_Name == this->mc_NodeName) &&
          (orc_Config.c_NodeConfigs[u32_ConfigCounter].c_DeviceType == this->mc_DeviceType))
      {
         this->me_StateSecureAuthentication = orc_Config.c_NodeConfigs[u32_ConfigCounter].e_StateSecureAuthentication;
         this->me_StateDebugger = orc_Config.c_NodeConfigs[u32_ConfigCounter].e_StateDebugger;
         this->me_StateTrafficEncryption = orc_Config.c_NodeConfigs[u32_ConfigCounter].e_StateTrafficEncryption;
         break;
      }
   }

   // update data handling
   tgl_assert(C_PuiSvHandler::h_GetInstance()->SetNodeUpdateInformationStates(
                 this->mu32_ViewIndex, this->mu32_NodeIndex,
                 this->me_StateSecureAuthentication, this->me_StateDebugger,
                 this->me_StateTrafficEncryption) == C_NO_ERR);

   // update UI
   this->m_ShowSecurityStates();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Checks all paths for existence

   \param[out]  oru32_CountFiles             Number of files
   \param[out]  opc_FlashwareWarningsApps    App names of apps with flashware warnings
   \param[out]  opc_MissingApps              App names of apps with missing data block files
   \param[out]  opc_MissingParamFiles        App names of apps with missing parameter set image files
   \param[out]  opc_MissingFiles             App names of apps with missing files

   \return
   C_NO_ERR    All files are existent
   C_CONFIG    Minimum one file was not found
*/
//----------------------------------------------------------------------------------------------------------------------
int32_t C_SyvUpPacNodeWidget::CheckAllFiles(uint32_t & oru32_CountFiles, QStringList * const opc_FlashwareWarningsApps,
                                            QStringList * const opc_MissingApps,
                                            QStringList * const opc_MissingParamFiles,
                                            QStringList * const opc_MissingFiles) const
{
   int32_t s32_Return = C_NO_ERR;

   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      s32_Return += this->mc_DatablockWidgets[s32_DatablockCounter]->CheckAllFiles(oru32_CountFiles, opc_MissingApps,
                                                                                   opc_MissingParamFiles,
                                                                                   opc_FlashwareWarningsApps);
   }

   if (this->mpc_FilesWidget != NULL)
   {
      s32_Return += this->mpc_FilesWidget->CheckAllFiles(oru32_CountFiles, opc_MissingFiles,
                                                         opc_MissingParamFiles,
                                                         opc_FlashwareWarningsApps);
   }

   if (s32_Return != C_NO_ERR)
   {
      s32_Return = C_CONFIG;
   }

   this->mpc_Ui->pc_LabIconWarning->setVisible(s32_Return != C_NO_ERR);

   return s32_Return;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Check security settings changed

   \return
   Flags

   \retval   True    Security settings changed
   \retval   False   Security settings not changed
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_SyvUpPacNodeWidget::CheckSecuritySettingsChanged() const
{
   bool q_Retval;

   if ((this->me_StateSecureAuthentication != C_OscViewNodeUpdate::eST_SEC_NO_CHANGE) ||
       (this->me_StateDebugger != C_OscViewNodeUpdate::eST_DEB_NO_CHANGE) ||
       (this->me_StateTrafficEncryption != C_OscViewNodeUpdate::eST_TEN_NO_CHANGE))
   {
      q_Retval = true;
   }
   else
   {
      q_Retval = false;
   }
   return q_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Returns the section

   \param[in]  orc_Pos  Position of application

   \retval   NULL            No section list on the position
   \retval   Valid pointer   Pointer to section list
*/
//----------------------------------------------------------------------------------------------------------------------
C_SyvUpPacSectionNodeWidget * C_SyvUpPacNodeWidget::GetSectionList(const QPoint & orc_Pos) const
{
   C_SyvUpPacSectionNodeWidget * pc_Return = NULL;
   const QPoint c_AdaptedPosScrollArea = this->mpc_Ui->pc_ScrollAreaWidget->mapFrom(this->parentWidget(), orc_Pos);

   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      C_SyvUpPacSectionNodeDatablockWidget * const pc_DbWidget = this->mc_DatablockWidgets[s32_DatablockCounter];
      const QPoint c_AdaptedPosList = pc_DbWidget->mapFrom(this->mpc_Ui->pc_ScrollAreaWidget,
                                                           c_AdaptedPosScrollArea);
      if (pc_DbWidget->rect().contains(c_AdaptedPosList) == true)
      {
         pc_Return = pc_DbWidget;
         break;
      }
   }

   if ((pc_Return == NULL) &&
       (this->mpc_FilesWidget != NULL))
   {
      const QPoint c_AdaptedPosList = this->mpc_FilesWidget->mapFrom(this->mpc_Ui->pc_ScrollAreaWidget,
                                                                     c_AdaptedPosScrollArea);
      //c_AdaptedPosList = c_AdaptedPosScrollArea;
      if (this->mpc_FilesWidget->rect().contains(c_AdaptedPosList) == true)
      {
         pc_Return = this->mpc_FilesWidget;
      }
   }

   return pc_Return;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Returns and select the application on the position

   \param[in]  orc_Pos  Position of application

   \return
   Pointer to application
   NULL if no application was at the position
*/
//----------------------------------------------------------------------------------------------------------------------
C_SyvUpPacListNodeItemWidget * C_SyvUpPacNodeWidget::GetAndSelectApplication(const QPoint & orc_Pos)
const
{
   C_SyvUpPacListNodeItemWidget * pc_App = NULL;
   const QPoint c_AdaptedPos = this->mpc_Ui->pc_ScrollAreaWidget->mapFrom(this->parentWidget(), orc_Pos);

   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      const C_SyvUpPacSectionNodeDatablockWidget * const pc_DbWidget = this->mc_DatablockWidgets[s32_DatablockCounter];
      pc_App = pc_DbWidget->GetAndSelectApplication(c_AdaptedPos);

      if (pc_App != NULL)
      {
         break;
      }
   }

   if ((pc_App == NULL) &&
       (this->mpc_FilesWidget != NULL))
   {
      pc_App = this->mpc_FilesWidget->GetAndSelectApplication(c_AdaptedPos);
   }

   return pc_App;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Returns the application on the position

   \param[in]   orc_Pos       Position of application
   \param[out]  opu32_Number  Optional parameter for found app number

   \return
   Pointer to application
   NULL if no application was at the position
*/
//----------------------------------------------------------------------------------------------------------------------
C_SyvUpPacListNodeItemWidget * C_SyvUpPacNodeWidget::GetApplication(const QPoint & orc_Pos,
                                                                    uint32_t * const opu32_Number)
const
{
   C_SyvUpPacListNodeItemWidget * pc_App = NULL;
   const QPoint c_AdaptedPos = this->mpc_Ui->pc_ScrollAreaWidget->mapFrom(this->parentWidget(), orc_Pos);

   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      const C_SyvUpPacSectionNodeDatablockWidget * const pc_DbWidget = this->mc_DatablockWidgets[s32_DatablockCounter];
      pc_App = pc_DbWidget->GetApplication(c_AdaptedPos, opu32_Number);

      if (pc_App != NULL)
      {
         break;
      }
   }

   if (pc_App == NULL)
   {
      if (this->mpc_FilesWidget != NULL)
      {
         pc_App = this->mpc_FilesWidget->GetApplication(c_AdaptedPos, opu32_Number);
      }
   }

   return pc_App;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Returns the node index

   \return
   Current node index
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_SyvUpPacNodeWidget::GetNodeIndex(void) const
{
   return this->mu32_NodeIndex;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Returns view index

   \return
   View index
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_SyvUpPacNodeWidget::GetViewIndex(void) const
{
   return this->mu32_ViewIndex;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Returns the node name

   possible return value(s) and description

   \return
   Node name
*/
//----------------------------------------------------------------------------------------------------------------------
QString C_SyvUpPacNodeWidget::GetNodeName(void) const
{
   return this->mc_NodeName;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Returns the current position number

   \return
   Current position number
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_SyvUpPacNodeWidget::GetPositionNumber(void) const
{
   return this->mu32_PositionNumber;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Returns the flag if the node is a file based device

   \return
   true     Node is file based
   false    Node is not file based
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_SyvUpPacNodeWidget::IsFileBased(void) const
{
   return this->mq_FileBased;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Returns the flag if the node has a STW flashloader

   \return
   true     Node has STW flashloader
   false    Node has not STW flashloader
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_SyvUpPacNodeWidget::IsStwFlashloader(void) const
{
   return this->mq_StwFlashloader;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Creates and returns the update package with all information for the system update for the concrete node

   \param[out]  orc_ApplicationsToWrite   Vector with node update configuration
   \param[out]  opc_AllApplications       Optional vector with all node applications

   \return
   C_NO_ERR    Update package with all information created
   C_RD_WR     At least one file does not exist
   C_NOACT     No files for applications to write added
*/
//----------------------------------------------------------------------------------------------------------------------
int32_t C_SyvUpPacNodeWidget::GetUpdatePackage(C_OscSuSequences::C_DoFlash & orc_ApplicationsToWrite,
                                               C_OscSuSequences::C_DoFlash * const opc_AllApplications)
{
   int32_t s32_Return = C_NOACT;
   int32_t s32_DatablockCounter;

   this->mu32_FilesUpdated = 0U;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      const C_SyvUpPacSectionNodeDatablockWidget * const pc_DbWidget = this->mc_DatablockWidgets[s32_DatablockCounter];
      s32_Return = pc_DbWidget->GetUpdatePackage(orc_ApplicationsToWrite, opc_AllApplications,
                                                 this->mu32_FilesUpdated);
      if ((s32_Return != C_NOACT) && (s32_Return != C_NO_ERR))
      {
         // C_NOACT is in this case no error yet
         break;
      }
      else
      {
         // Nothing to do
      }
   }

   if (((s32_Return == C_NO_ERR) || (s32_Return == C_NOACT)) && (this->mpc_FilesWidget != NULL))
   {
      s32_Return = this->mpc_FilesWidget->GetUpdatePackage(orc_ApplicationsToWrite, opc_AllApplications,
                                                           this->mu32_FilesUpdated);
   }

   if ((s32_Return == C_NO_ERR) || (s32_Return == C_NOACT))
   {
      C_OscSuSequences::h_FillDoFlashWithSecurityOptions(this->me_StateSecureAuthentication,
                                                         this->me_StateTrafficEncryption,
                                                         this->me_StateDebugger,
                                                         orc_ApplicationsToWrite);
      if (opc_AllApplications != NULL)
      {
         C_OscSuSequences::h_FillDoFlashWithSecurityOptions(this->me_StateSecureAuthentication,
                                                            this->me_StateTrafficEncryption, this->me_StateDebugger,
                                                            *opc_AllApplications);
      }

      if (s32_Return == C_NOACT)
      {
         if (orc_ApplicationsToWrite.IsAnyActionRequired())
         {
            // C_NOACT is no error if update is required
            s32_Return = C_NO_ERR;
         }
      }
   }

   return s32_Return;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Collapsing all sections

   View for delegate
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::CollapseAll(void) const
{
   int32_t s32_DatablockCounter;

   this->mpc_Ui->pc_ScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      C_SyvUpPacSectionNodeDatablockWidget * const pc_DbWidget = this->mc_DatablockWidgets[s32_DatablockCounter];
      pc_DbWidget->Expand(false);
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->mpc_FilesWidget->Expand(false);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief Set empty optional sections visible flag and update visibility.

   \param[in]  oq_Visible  true: show sections   false: hide sections
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::SetEmptyOptionalSectionsVisible(const bool oq_Visible)
{
   // remember
   this->mq_EmptyOptionalSectionsVisible = oq_Visible;

   // update visibility
   this->UpdateSectionsVisibility();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief Update visibility of sections

   Show or hide sections "Parameter Set Images" and "Files" if there are no files in this sections.
   Do not touch sections that contain files.
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::UpdateSectionsVisibility(void) const
{
   // files
   if (this->mpc_FilesWidget != NULL) // never visible for non-file-based node
   {
      if (this->mpc_FilesWidget->GetFileCount() == 0)
      {
         this->mpc_FilesWidget->setVisible(this->mq_EmptyOptionalSectionsVisible);
         if (this->mpc_FilesWidgetSeparator != NULL)
         {
            // Hide the separator. Could be NULL when mpc_FilesWidget is not NULL if no the node has no datablocks
            this->mpc_FilesWidgetSeparator->setVisible(this->mq_EmptyOptionalSectionsVisible);
         }
      }
      else
      {
         this->mpc_FilesWidget->setVisible(true);
         if (this->mpc_FilesWidgetSeparator != NULL)
         {
            this->mpc_FilesWidgetSeparator->setVisible(true);
         }
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Overwritten show event slot

   Here: Adapt the icon position and layout state

   \param[in,out]  opc_Event  Event identification and information
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::resizeEvent(QResizeEvent * const opc_Event)
{
   QWidget::resizeEvent(opc_Event);

   if (this->height() < mhs32_LAYOUT_THRESHOLD)
   {
      this->mpc_Ui->pc_ScrollArea->setVisible(false);
      this->mpc_Ui->pc_FrameSepTop->setVisible(false);
      this->mpc_Ui->pc_WidgetTitle->setMinimumHeight(25);
   }
   else
   {
      this->mpc_Ui->pc_ScrollArea->setVisible(true);
      this->mpc_Ui->pc_FrameSepTop->setVisible(true);
      this->mpc_Ui->pc_WidgetTitle->setMinimumHeight(45);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Overwritten drag enter event slot

   Here: Accept external files

   \param[in,out]  opc_Event  Event identification and information
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::dragEnterEvent(QDragEnterEvent * const opc_Event)
{
   if (this->mq_Connected == false)
   {
      const QMimeData * const pc_MimeData = opc_Event->mimeData();

      if (pc_MimeData->hasUrls() == true)
      {
         opc_Event->accept();
      }
   }
   else
   {
      const QSize c_SIZE(36, 36);

      // Accept always to get the dragLeaveEvent to reset the size of the lock icon
      opc_Event->accept();

      this->mpc_Ui->pc_LabIconLock->setMinimumSize(c_SIZE);
      this->mpc_Ui->pc_LabIconLock->setMaximumSize(c_SIZE);
   }

   QWidget::dragEnterEvent(opc_Event);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Overwritten drag move event slot

   Here: Accept external files

   \param[in,out]  opc_Event  Event identification and information
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::dragMoveEvent(QDragMoveEvent * const opc_Event)
{
   if (this->mq_Connected == false)
   {
      const QMimeData * const pc_MimeData = opc_Event->mimeData();

      if (pc_MimeData->hasUrls() == true)
      {
         const QPoint c_AdaptedPos = this->mpc_Ui->pc_ScrollAreaWidget->mapFrom(this, opc_Event->pos());

         // Get Application expects coordinate from the parent of this widget
         if (this->m_CheckMime(pc_MimeData, c_AdaptedPos) == true)
         {
            opc_Event->accept();
         }
         else
         {
            opc_Event->ignore();
         }
      }
   }
   else
   {
      opc_Event->ignore();
   }

   QWidget::dragMoveEvent(opc_Event);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Overwritten drag leave event slot

   Here: Deactivate selection of apps

   \param[in,out]  opc_Event  Event identification and information
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::dragLeaveEvent(QDragLeaveEvent * const opc_Event)
{
   const QSize c_SIZE(24, 24);
   int32_t s32_DatablockCounter;

   this->mpc_Ui->pc_LabIconLock->setMinimumSize(c_SIZE);
   this->mpc_Ui->pc_LabIconLock->setMaximumSize(c_SIZE);

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      const C_SyvUpPacSectionNodeDatablockWidget * const pc_DbWidget = this->mc_DatablockWidgets[s32_DatablockCounter];
      this->m_SetApplicationsUnselected(pc_DbWidget);
   }

   if (this->mpc_FilesWidget != NULL)
   {
      this->m_SetApplicationsUnselected(this->mpc_FilesWidget);
   }

   QWidget::dragLeaveEvent(opc_Event);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Overwritten drop event slot

   Here: Handle dropped files

   \param[in,out]  opc_Event  Event identification and information
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::dropEvent(QDropEvent * const opc_Event)
{
   if (this->mq_Connected == false)
   {
      const QMimeData * const pc_MimeData = opc_Event->mimeData();
      QStringList c_FilePathsDatablocks;
      QStringList c_FilePathsParamsetFiles;
      QStringList c_FilePathsFileBased;
      QStringList c_FilePathsPemFiles;
      C_SyvUpPacListNodeItemWidget * pc_App = NULL;
      const QPoint c_AdaptedPos = this->mpc_Ui->pc_ScrollAreaWidget->mapFrom(this, opc_Event->pos());

      if (this->m_CheckMime(pc_MimeData, c_AdaptedPos, &c_FilePathsDatablocks,
                            &c_FilePathsParamsetFiles,
                            &c_FilePathsFileBased,
                            &c_FilePathsPemFiles,
                            &pc_App) == true)
      {
         const uint8_t u8_TIMER_THRESHOLD_IN_MSEC = 100;

         QTimer::singleShot(u8_TIMER_THRESHOLD_IN_MSEC, this,
                            [this, c_FilePathsDatablocks, pc_App, c_FilePathsParamsetFiles, c_FilePathsFileBased,
                             c_FilePathsPemFiles, opc_Event] ()
         {
            QStringList c_TimerFilePathsDatablocks = c_FilePathsDatablocks;
            C_SyvUpPacListNodeItemWidget * const pc_TimerApp = pc_App;
            const QString c_Folder = C_PuiProject::h_GetInstance()->GetFolderPath();

            if ((pc_App != NULL) &&
                (c_FilePathsDatablocks.size() == 1))
            {
  // Datablock only

               // Check if relative paths are possible and appreciated
               c_TimerFilePathsDatablocks[0] =
                  C_ImpUtil::h_AskUserToSaveRelativePath(this, c_TimerFilePathsDatablocks[0],
                                                         c_Folder);
               if (c_TimerFilePathsDatablocks[0] != "")
               {
                  this->AdaptFile(c_TimerFilePathsDatablocks[0], pc_TimerApp);
               }

               if (pc_TimerApp != NULL)
               {
                  pc_TimerApp->SetSelected(false);
               }
            }
            else
            {
  // Param sets and file based entries

               QStringList c_TimerFilePathsParamsetFiles = c_FilePathsParamsetFiles;
               QStringList c_TimerFilePathsFileBased = c_FilePathsFileBased;
               QStringList c_TimerFilePathsPemFiles = c_FilePathsPemFiles;

  // Check if relative paths are possible and appreciated (for all files ask once)
               QStringList c_PathsParamAndPemAndFile;

               // Concatenate paths
               c_PathsParamAndPemAndFile.append(c_TimerFilePathsParamsetFiles);
               c_PathsParamAndPemAndFile.append(c_TimerFilePathsFileBased);
               c_PathsParamAndPemAndFile.append(c_TimerFilePathsPemFiles);

               c_PathsParamAndPemAndFile =
                  C_ImpUtil::h_AskUserToSaveRelativePath(this, c_PathsParamAndPemAndFile, c_Folder);

               if (c_PathsParamAndPemAndFile.size() > 0)
               {
  // Re-split paths
                  tgl_assert(c_PathsParamAndPemAndFile.size() ==
                             (c_TimerFilePathsParamsetFiles.size() + c_TimerFilePathsFileBased.size() +
                              c_TimerFilePathsPemFiles.size()));

                  c_TimerFilePathsParamsetFiles = c_PathsParamAndPemAndFile.mid(0,
                                                                                c_TimerFilePathsParamsetFiles.size());

                  c_TimerFilePathsFileBased = c_PathsParamAndPemAndFile.mid(
                     c_TimerFilePathsParamsetFiles.size(), c_TimerFilePathsFileBased.size());

                  c_TimerFilePathsPemFiles = c_PathsParamAndPemAndFile.mid(
                     c_TimerFilePathsParamsetFiles.size() + c_TimerFilePathsFileBased.size());

                  if ((pc_TimerApp != NULL) &&
                      (c_TimerFilePathsFileBased.size() == 1) &&
                      (c_TimerFilePathsParamsetFiles.size() == 0) &&
                      (c_TimerFilePathsPemFiles.size() == 0))
                  {
  // Replace one file based entry
                     this->AdaptFile(c_TimerFilePathsFileBased[0], pc_TimerApp);
                  }
                  else if ((pc_TimerApp != NULL) &&
                           (c_TimerFilePathsFileBased.size() == 0) &&
                           (c_TimerFilePathsParamsetFiles.size() == 1) &&
                           (c_TimerFilePathsPemFiles.size() == 0))
                  {
  // Replace one parameter set image entry
                     this->AdaptFile(c_TimerFilePathsParamsetFiles[0], pc_TimerApp);
                  }
                  else if ((pc_TimerApp != NULL) &&
                           (c_TimerFilePathsFileBased.size() == 0) &&
                           (c_TimerFilePathsParamsetFiles.size() == 0) &&
                           (c_TimerFilePathsPemFiles.size() == 1))
                  {
  // Replace one PEM file entry
                     this->AdaptFile(c_TimerFilePathsPemFiles[0], pc_TimerApp);
                  }
                  else
                  {
                     int32_t s32_TimerFileCounter = 0;

  // Add all files as new
                     while (s32_TimerFileCounter < c_TimerFilePathsFileBased.size())
                     {
  // Add new file. If list does not support adding new files, nothing will happen
                        this->AddNewFile(c_TimerFilePathsFileBased[s32_TimerFileCounter], false, false);
                        s32_TimerFileCounter = s32_TimerFileCounter + 1;
                     }

                     s32_TimerFileCounter = 0;

                     while (s32_TimerFileCounter < c_TimerFilePathsParamsetFiles.size())
                     {
  // Add new file. If list does not support adding new files, nothing will happen
                        this->AddNewFile(c_TimerFilePathsParamsetFiles[s32_TimerFileCounter], true, false);
                        s32_TimerFileCounter = s32_TimerFileCounter + 1;
                     }

                     s32_TimerFileCounter = 0;

                     while (s32_TimerFileCounter < c_TimerFilePathsPemFiles.size())
                     {
  // Add new file. If list does not support adding new files, nothing will happen
                        this->AddNewFile(c_TimerFilePathsPemFiles[s32_TimerFileCounter], false, true);
                        s32_TimerFileCounter = s32_TimerFileCounter + 1;
                     }
                  }
               }
               if (pc_App != NULL)
               {
                  pc_App->SetSelected(false);
               }
            }
            QWidget::dropEvent(opc_Event);
         }
                            );
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Initialization
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_Init(void)
{
   const C_OscNode * const pc_Node = C_PuiSdHandler::h_GetInstance()->GetOscNodeConst(this->mu32_NodeIndex);
   QSpacerItem * const pc_Spacer = new QSpacerItem(0, 3, QSizePolicy::Minimum, QSizePolicy::Expanding);

   tgl_assert(pc_Node != NULL);
   if (pc_Node != NULL)
   {
      uint32_t u32_DatablockParamSetFiles = 0U;
      uint32_t u32_DatablockCounter;
      uint32_t u32_ViewDataBlockPathNumber = 0;

      tgl_assert(pc_Node->pc_DeviceDefinition != NULL);
      tgl_assert(pc_Node->u32_SubDeviceIndex < pc_Node->pc_DeviceDefinition->c_SubDevices.size());
      this->mq_FileBased =
         pc_Node->pc_DeviceDefinition->c_SubDevices[pc_Node->u32_SubDeviceIndex].q_FlashloaderOpenSydeIsFileBased;
      this->mq_StwFlashloader = (pc_Node->c_Properties.e_FlashLoader == C_OscNodeProperties::eFL_STW);
      this->mc_DeviceType = pc_Node->c_DeviceType.c_str();

      // Only relevant if the node has datablocks
      for (u32_DatablockCounter = 0U; u32_DatablockCounter < pc_Node->c_Applications.size(); ++u32_DatablockCounter)
      {
         C_SyvUpPacSectionNodeDatablockWidget * const pc_Datablock = new C_SyvUpPacSectionNodeDatablockWidget(
            this);
         this->mpc_Ui->pc_ScrollAreaLayout->addWidget(pc_Datablock);
         this->mc_DatablockWidgets.push_back(pc_Datablock);

         pc_Datablock->InitWidget(this->mu32_ViewIndex, this->mu32_PositionNumber,
                                  this->mu32_NodeIndex, this->mc_NodeName, u32_DatablockCounter,
                                  u32_ViewDataBlockPathNumber);

         // Special case, parameter set image files in a datablock. Necessary to know the reserved saved
         // paths of the parameter set image file for the files widget
         u32_DatablockParamSetFiles += pc_Datablock->GetParamSetFileCount();

         if (pc_Node->c_Applications[u32_DatablockCounter].e_Type ==
             stw::opensyde_core::C_OscNodeApplication::ePARAMETER_SET_HALC)
         {
            // Special case: A HALC NVM node
            this->mq_NvmHalcBased = true;
            tgl_assert(u32_DatablockParamSetFiles > 0);
         }
         else
         {
            ++u32_ViewDataBlockPathNumber;
         }

         // Add separator as long it is not the last widget
         if ((static_cast<uint32_t>(u32_DatablockCounter) < (pc_Node->c_Applications.size() - 1U)) ||
             ((this->mq_StwFlashloader == false) && (this->mq_NvmHalcBased == false)))
         {
            this->m_AddSeparatorToScrollArea(static_cast<uint32_t>(u32_DatablockCounter) ==
                                             (pc_Node->c_Applications.size() - 1U));
         }
      } //lint !e429  //no memory leak because of the parent of pc_Datablock and the Qt memory management

      // Check if an "Other files" section is necessary
      // It is only necessary for file based devices and can get psi files without restrictions
      if (this->mq_StwFlashloader == false)
      {
         tgl_assert(this->mpc_FilesWidget == NULL);
         this->mpc_FilesWidget = new C_SyvUpPacSectionNodeFilesWidget(this);
         this->mpc_Ui->pc_ScrollAreaLayout->addWidget(this->mpc_FilesWidget);

         this->mpc_FilesWidget->SetCountSkippedParamSetFiles(u32_DatablockParamSetFiles);
         // last parameter is "0", since this case has no Data Block output files
         this->mpc_FilesWidget->InitWidget(this->mu32_ViewIndex, this->mu32_PositionNumber,
                                           this->mu32_NodeIndex, this->mc_NodeName,
                                           static_cast<uint32_t>(pc_Node->c_Applications.size()), 0);
      }

      // security settings (for openSYDE nodes only)
      this->mq_ShowAddSecurityButton = (pc_Node->c_Properties.e_FlashLoader == C_OscNodeProperties::eFL_OPEN_SYDE);
      this->mpc_Ui->pc_PbAddSecurityPackage->setVisible(this->mq_ShowAddSecurityButton);
      const C_PuiSvData * const pc_View = C_PuiSvHandler::h_GetInstance()->GetView(this->mu32_ViewIndex);
      if (pc_View != NULL)
      {
         const C_OscViewNodeUpdate * const pc_UpdateInfo = pc_View->GetNodeUpdateInformation(this->mu32_NodeIndex);
         if (pc_UpdateInfo != NULL)
         {
            pc_UpdateInfo->GetStates(this->me_StateSecureAuthentication, this->me_StateDebugger,
                                     this->me_StateTrafficEncryption);
            this->m_ShowSecurityStates();
         }
      }

      // Show menu with "Add security package" only if file based and X.App support is enabled:
      if ((pc_Node->c_Properties.q_XappSupport == true) && (this->mq_FileBased == true))
      {
         this->mpc_Ui->pc_PbAddSecurityPackage->SetToolTipInformation(
            C_GtGetText::h_GetText("Security Settings"),
            C_GtGetText::h_GetText(
               "Manage the node's security settings like authentication, traffic encryption and debugger mode. \n\n"
               "For nodes with X.App support: create Security Certificate Package (*.syde_xcert) that enables "
               "file-based targets to execute the openSYDE client security features "
               "like 'Secure Authentication' and 'Secure Updates'."));

         //menu
         this->mpc_SecurityMenu = new C_OgeMuSections(this);
         this->mpc_SecurityMenu->addAction(C_GtGetText::h_GetText("Security Settings"),
                                           this, &C_SyvUpPacNodeWidget::m_OpenSecuritySettings);
         this->mpc_SecurityMenu->addAction(C_GtGetText::h_GetText("Create Security Package"),
                                           this, &C_SyvUpPacNodeWidget::m_AddSecurityCertificatePackage);
         this->mpc_SecurityMenu->setMinimumWidth(165);
         this->mpc_Ui->pc_PbAddSecurityPackage->setMenu(this->mpc_SecurityMenu);
      }
      else
      {
         this->mpc_Ui->pc_PbAddSecurityPackage->SetToolTipInformation(
            C_GtGetText::h_GetText("Security Settings"),
            C_GtGetText::h_GetText(
               "Manage the node's security settings like authentication, traffic encryption and debugger mode."));
         connect(this->mpc_Ui->pc_PbAddSecurityPackage, &stw::opensyde_gui_elements::C_OgePubIconMenu::clicked,
                 this, &C_SyvUpPacNodeWidget::m_OpenSecuritySettings);
      }
   }

   this->mpc_Ui->pc_ScrollAreaLayout->addSpacerItem(pc_Spacer);
   this->mpc_Ui->pc_ScrollAreaLayout->setStretch(this->mpc_Ui->pc_ScrollAreaLayout->count() - 1, 1);
} //lint !e429  //no memory leak because of the parent of pc_Spacer and the Qt memory management

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Adds a separator to the scroll area

   Used from generated code

   \param[in]  oq_FilesWidgetSeparator    Files widget separator
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_AddSeparatorToScrollArea(const bool oq_FilesWidgetSeparator)
{
   stw::opensyde_gui_elements::C_OgeFraSeparator * const pc_Separator =
      new stw::opensyde_gui_elements::C_OgeFraSeparator(this);
   QSizePolicy c_SizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
   c_SizePolicy.setHorizontalStretch(0);
   c_SizePolicy.setVerticalStretch(0);
   c_SizePolicy.setHeightForWidth(pc_Separator->sizePolicy().hasHeightForWidth());

   stw::opensyde_gui_logic::C_OgeWiUtil::h_ApplyStylesheetProperty(pc_Separator, "HasColor9Background", true);
   pc_Separator->setSizePolicy(c_SizePolicy);
   pc_Separator->setMinimumSize(QSize(0, 1));
   pc_Separator->setMaximumSize(QSize(16777215, 1));
   pc_Separator->setFrameShape(QFrame::StyledPanel);
   pc_Separator->setFrameShadow(QFrame::Raised);

   this->mpc_Ui->pc_ScrollAreaWidget->layout()->addWidget(pc_Separator);

   if (oq_FilesWidgetSeparator == true)
   {
      // Save the files widget separator for hiding it
      this->mpc_FilesWidgetSeparator = pc_Separator;
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Update of the title label
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_UpdateTitle(void) const
{
   this->mpc_Ui->pc_Title->setText(static_cast<QString>("#%1 - %2").arg(QString::number(this->mu32_PositionNumber + 1U),
                                                                        this->mc_NodeName));
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Returns the number of all files in all sections

   \return
   Number of files
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_SyvUpPacNodeWidget::m_GetFileCount(void) const
{
   uint32_t u32_Count = 0U;

   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0U; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      const C_SyvUpPacSectionNodeDatablockWidget * const pc_DbWidget = this->mc_DatablockWidgets[s32_DatablockCounter];
      u32_Count += pc_DbWidget->GetFileCount();
   }

   if (this->mpc_FilesWidget != NULL)
   {
      u32_Count += this->mpc_FilesWidget->GetFileCount();
   }

   return u32_Count;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Returns the current relevant list for the current updating/transferring file/application

  This function use the value mu32_FilesUpdated as reference. The current file shall not be calculated into
  mu32_FilesUpdated before the call of this function.

   \retval   Valid pointer    Pointer to the list, which has the current updated file/application
*/
//----------------------------------------------------------------------------------------------------------------------
C_SyvUpPacSectionNodeWidget * C_SyvUpPacNodeWidget::m_GetNextListInUpdateOrder(void) const
{
   C_SyvUpPacSectionNodeWidget * pc_List = NULL;
   bool q_ListFound = false;

   int32_t s32_DatablockCounter;

   for (s32_DatablockCounter = 0; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
   {
      pc_List = this->mc_DatablockWidgets[s32_DatablockCounter];

      // Check for application datablocks first
      if (pc_List->GetPrimaryFileCount() > 0U)
      {
         // No more files updated than current datablock. Do not check next section.
         if (pc_List->GetSectionState() != C_SyvUpPacListNodeItemWidget::hu32_STATE_FINISHED)
         {
            q_ListFound = true;
            break;
         }
      }
   }

   if (q_ListFound == false)
   {
      for (s32_DatablockCounter = 0; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
      {
         pc_List = this->mc_DatablockWidgets[s32_DatablockCounter];

         // Check for psi datablocks after the application datablocks
         if (pc_List->GetParamSetFileCount() > 0U)
         {
            // No more files updated than current datablock. Do not check next section.
            if (pc_List->GetSectionState() != C_SyvUpPacListNodeItemWidget::hu32_STATE_FINISHED)
            {
               q_ListFound = true;
               break;
            }
         }
      }
   }

   // More files updated than datablocks. Check next section.
   if (q_ListFound == false)
   {
      if (this->mpc_FilesWidget != NULL)
      {
         // Do not check for finished state here. If no list was already found, a state configuration error for a PEM
         // file was probably detected, so the error belongs to the "other files", but the finished state does not match

         // Current file is in file based section
         pc_List = this->mpc_FilesWidget;
      }
      else
      {
         // Shall not happen
         tgl_assert(false);
      }
   }

   tgl_assert(pc_List != NULL);

   return pc_List;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Sets all applications of the specific list unselected

   \param[in]  opc_List    List with application to adapt
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_SetApplicationsUnselected(const C_SyvUpPacSectionNodeWidget * const opc_List)
const
{
   uint32_t u32_AppCounter;

   for (u32_AppCounter = 0U; u32_AppCounter < opc_List->GetFileCount(); ++u32_AppCounter)
   {
      opc_List->SetApplicationSelect(u32_AppCounter, false);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Returns the list parent of a specific app

   \param[in]  opc_App  Application widget

   \return
   Valid pointer     Pointer to list widget with this app as child
   NULL              No parent was found
*/
//----------------------------------------------------------------------------------------------------------------------
C_SyvUpPacSectionNodeWidget * C_SyvUpPacNodeWidget::m_GetAppParentList(C_SyvUpPacListNodeItemWidget * const opc_App)
const
{
   C_SyvUpPacSectionNodeWidget * pc_Parent = NULL;

   if (opc_App != NULL)
   {
      pc_Parent = dynamic_cast<C_SyvUpPacSectionNodeWidget *>(opc_App->GetListParent());

      tgl_assert(pc_Parent != NULL);
   }

   return pc_Parent;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Compare all files in sections data blocks and files with input file.

   If file is already contained in update package, an information message is shown.

   \param[in]  orc_File    Input file

   \retval   true    File is already contained
   \retval   false   File is new
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_SyvUpPacNodeWidget::m_CheckFileAlreadyContained(const QString & orc_File)
{
   const C_OscNode * const pc_Node = C_PuiSdHandler::h_GetInstance()->GetOscNodeConst(this->mu32_NodeIndex);
   const C_PuiSvData * const pc_View = C_PuiSvHandler::h_GetInstance()->GetView(this->mu32_ViewIndex);
   bool q_Retval = false;

   if ((pc_Node != NULL) &&
       (pc_View != NULL))
   {
      const QString c_AbsoluteFile = C_PuiUtil::h_GetResolvedAbsPathFromProject(orc_File);
      std::vector<C_SclString> c_Paths;

      // compare with existing data block files
      c_Paths = pc_View->GetNodeUpdateInformation(this->mu32_NodeIndex)->GetPaths(C_OscViewNodeUpdate::eFTP_DATA_BLOCK);
      for (std::vector<C_SclString>::const_iterator c_It = c_Paths.begin(); c_It != c_Paths.end(); ++c_It)
      {
         if ((c_AbsoluteFile == C_PuiUtil::h_GetResolvedAbsPathFromProject((*c_It).c_str())) ||
             (static_cast<QFileInfo>(c_AbsoluteFile).fileName() ==
              static_cast<QFileInfo>(C_PuiUtil::h_GetResolvedAbsPathFromProject((*c_It).c_str())).fileName()))
         {
            q_Retval = true;
            break;
         }
      }

      // compare with existing file based files
      if (q_Retval == false)
      {
         c_Paths =
            pc_View->GetNodeUpdateInformation(this->mu32_NodeIndex)->GetPaths(C_OscViewNodeUpdate::eFTP_FILE_BASED);
         for (std::vector<C_SclString>::const_iterator c_It = c_Paths.begin(); c_It != c_Paths.end(); ++c_It)
         {
            // variables resolve not necessary
            if ((c_AbsoluteFile == C_PuiUtil::h_GetAbsolutePathFromProject((*c_It).c_str())) ||
                (static_cast<QFileInfo>(c_AbsoluteFile).fileName() ==
                 static_cast<QFileInfo>(C_PuiUtil::h_GetAbsolutePathFromProject((*c_It).c_str())).fileName()))
            {
               q_Retval = true;
               break;
            }
         }
      }
   }

   if (q_Retval == true)
   {
      // inform user that file already exists
      C_OgeWiCustomMessage c_Message(this);
      c_Message.SetHeading(C_GtGetText::h_GetText("Add file"));
      c_Message.SetDescription(static_cast<QString>(C_GtGetText::h_GetText(
                                                       "The file is already contained in the Update Package "
                                                       "for this node and therefore not added again.")));
      c_Message.SetDetails(C_PuiUtil::h_GetResolvedAbsPathFromProject(orc_File));
      c_Message.Execute();
   }

   return q_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Check for multiple security certificate packages and warn the user. No further action.

   \param[in]  orc_File    File path of new file
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_CheckForMultipleSecurityCertificatePackages(const QString & orc_File)
{
   if (("." + static_cast<QFileInfo>(orc_File).suffix().toLower()) == C_OscXceBase::h_GetPackageExtension().c_str())
   {
      const C_OscNode * const pc_Node = C_PuiSdHandler::h_GetInstance()->GetOscNodeConst(this->mu32_NodeIndex);
      const C_PuiSvData * const pc_View = C_PuiSvHandler::h_GetInstance()->GetView(this->mu32_ViewIndex);
      uint32_t u32_NumberOfSecurityPacks = 0;
      QString c_FoundPaths;

      if ((pc_Node != NULL) && (pc_View != NULL))
      {
         // check only file based files as it is very unlikely to have data blocks with security certificate packages
         const std::vector<C_SclString> c_Paths =
            pc_View->GetNodeUpdateInformation(this->mu32_NodeIndex)->GetPaths(C_OscViewNodeUpdate::eFTP_FILE_BASED);

         for (std::vector<C_SclString>::const_iterator c_It = c_Paths.begin(); c_It != c_Paths.end(); ++c_It)
         {
            if (("." + static_cast<QFileInfo>((*c_It).c_str()).suffix().toLower()) ==
                C_OscXceBase::h_GetPackageExtension().c_str())
            {
               c_FoundPaths += (*c_It).c_str();
               c_FoundPaths += "\n";
               u32_NumberOfSecurityPacks++;
            }
         }
      }

      if (u32_NumberOfSecurityPacks > 1)
      {
         // inform user that there are multiple security certificate packages
         C_OgeWiCustomMessage c_Message(this, C_OgeWiCustomMessage::eWARNING);
         c_Message.SetHeading(C_GtGetText::h_GetText("Multiple Security Certificate Packages"));
         c_Message.SetDescription(
            static_cast<QString>(C_GtGetText::h_GetText("There are multiple security certificate packages contained "
                                                        "in the update package of node %1.")).
            arg(pc_Node->c_Properties.c_Name.c_str()));
         c_Message.SetDetails(
            static_cast<QString>(C_GtGetText::h_GetText(
                                    "The node can probably only handle one security certificate package "
                                    "and thus the rest will be ignored. You can remove unused packages.\n\n"
                                    "The following security certificate packages are contained in the update package:\n"
                                    "%1"))
            .arg(c_FoundPaths));
         c_Message.SetCustomMinHeight(200, 300);
         c_Message.Execute();
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Ask for authentication flag activation when user added a PEM file
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_AskForAuthFlagAdaption(void)
{
   // only ask if authentication is not yet set to "activate"
   if (this->me_StateSecureAuthentication != opensyde_core::C_OscViewNodeUpdate::eST_SEC_ACTIVATE)
   {
      C_OgeWiCustomMessage c_MessageResult(this, C_OgeWiCustomMessage::eQUESTION);
      c_MessageResult.SetHeading(C_GtGetText::h_GetText("Activate Authentication"));
      c_MessageResult.SetDescription(
         C_GtGetText::h_GetText("You added a PEM file. Do you want to activate secure authentication on the device?"));
      c_MessageResult.SetOkButtonText(C_GtGetText::h_GetText("Activate Authentication"));
      c_MessageResult.SetNoButtonText(C_GtGetText::h_GetText("Cancel"));
      if (c_MessageResult.Execute() == C_OgeWiCustomMessage::eOK)
      {
         this->me_StateSecureAuthentication = opensyde_core::C_OscViewNodeUpdate::eST_SEC_ACTIVATE;

         // update data handling
         tgl_assert(C_PuiSvHandler::h_GetInstance()->SetNodeUpdateInformationStates(
                       this->mu32_ViewIndex, this->mu32_NodeIndex,
                       this->me_StateSecureAuthentication, this->me_StateDebugger,
                       this->me_StateTrafficEncryption) == C_NO_ERR);

         // update UI
         this->m_ShowSecurityStates();
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Check if mime valid

   \param[in]   opc_Mime                  Mime to check
   \param[in]   orc_Pos                   Mouse position
   \param[out]  opc_FilePathsDatablocks   File paths which could be used for datablock list
   \param[out]  opc_FilePathsParamsets    File paths which could be used for parameter set image list
   \param[out]  opc_FilePathsFileBased    File paths which could be used for file based list
   \param[out]  opc_RelevantPemFilePaths  PEM file paths which could be used for file based list
   \param[out]  oppc_App                  Found application widget

   \return
   true  Valid
   false Invalid
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_SyvUpPacNodeWidget::m_CheckMime(const QMimeData * const opc_Mime, const QPoint & orc_Pos,
                                       QStringList * const opc_FilePathsDatablocks,
                                       QStringList * const opc_FilePathsParamsets,
                                       QStringList * const opc_FilePathsFileBased,
                                       QStringList * const opc_RelevantPemFilePaths,
                                       C_SyvUpPacListNodeItemWidget ** const oppc_App) const
{
   bool q_Retval = false;

   // Check the mime parameter
   if ((opc_Mime != NULL) &&
       (opc_Mime->hasUrls() == true))
   {
      QStringList c_PathList;
      const QList<QUrl> c_UrlList = opc_Mime->urls();
      QFileInfo c_File;
      int32_t s32_FileCounter;
      bool q_FilesValid = true;

      // extract the local paths of the files
      for (int32_t s32_It = 0; s32_It < c_UrlList.size(); ++s32_It)
      {
         c_PathList.append(c_UrlList.at(s32_It).toLocalFile());
      }

      // Check all paths
      for (s32_FileCounter = 0U; s32_FileCounter < c_PathList.size(); ++s32_FileCounter)
      {
         c_File.setFile(c_PathList[s32_FileCounter]);
         if ((c_File.exists() == false) || (c_File.isFile() == false))
         {
            q_FilesValid = false;
            break;
         }
      }

      if (q_FilesValid == true)
      {
         int32_t s32_DatablockCounter;

         // Check all possible types
         for (s32_DatablockCounter = 0; s32_DatablockCounter < this->mc_DatablockWidgets.size(); ++s32_DatablockCounter)
         {
            q_Retval = this->mc_DatablockWidgets[s32_DatablockCounter]->CheckMime(c_PathList, orc_Pos,
                                                                                  opc_FilePathsDatablocks,
                                                                                  opc_FilePathsParamsets,
                                                                                  NULL,
                                                                                  oppc_App);

            if (q_Retval == true)
            {
               // If a datablock is possible, no other datablock is possible
               break;
            }
         }

         // If a datablock is possible, no other list is possible
         if ((q_Retval == false) &&
             (this->mpc_FilesWidget != NULL))
         {
            // Check if no file/parameter set image operation is possible or the caller wants to know all possibilities
            // In this case both checks are necessary
            q_Retval = this->mpc_FilesWidget->CheckMime(c_PathList, orc_Pos, opc_FilePathsFileBased,
                                                        opc_FilePathsParamsets,
                                                        opc_RelevantPemFilePaths,
                                                        oppc_App);
         }
      }
   }

   return q_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Add a new Security Certificate Package
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_AddSecurityCertificatePackage()
{
   const QPointer<C_OgePopUpDialog> c_PopUpDialog = new C_OgePopUpDialog(this, this);
   C_SyvUpPacSecurityCertificatePackageDialog * const pc_SecurityCertificatePackageDialog =
      new C_SyvUpPacSecurityCertificatePackageDialog(*c_PopUpDialog);

   //Resize
   c_PopUpDialog->SetSize(QSize(1152, 853));

   Q_UNUSED(pc_SecurityCertificatePackageDialog)

   // "Create" clicked
   if (c_PopUpDialog->exec() == static_cast<int32_t>(QDialog::Accepted))
   {
      const bool q_OptionAddPemFiles = pc_SecurityCertificatePackageDialog->GetOptionAddPemFiles();
      const bool q_OptionAddSecureAuthentication =
         pc_SecurityCertificatePackageDialog->GetOptionAddSecureAuthentication();
      const QString c_Password = pc_SecurityCertificatePackageDialog->GetPassword();
      const QString c_PublicKeyPath = pc_SecurityCertificatePackageDialog->GetPublicKeyPath();
      const std::vector<stw::scl::C_SclString> c_PemFiles = pc_SecurityCertificatePackageDialog->GetPemFiles();
      this->m_OnCreatePackage(c_PublicKeyPath, c_Password, c_PemFiles, q_OptionAddPemFiles,
                              q_OptionAddSecureAuthentication);
   }
   if (c_PopUpDialog != NULL)
   {
      c_PopUpDialog->HideOverlay();
      c_PopUpDialog->deleteLater();
   }
} //lint !e429  //no memory leak because of the parent of c_PopUpDialog and the Qt memory management

//----------------------------------------------------------------------------------------------------------------------
/*! \brief   Creates the security certificate package

   \param[in]       orc_PublicKeyPath                    pem file path
   \param[in]       orc_Password                         security password
   \param[in, out]  orc_CertificatesPath                 list of pem files added
   \param[in]       oq_OptionAddPemFiles                 Option add pem files
   \param[in]       oq_OptionAddSecureAuthentication   Option add secure authentication
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_OnCreatePackage(const QString & orc_PublicKeyPath, const QString & orc_Password,
                                             const std::vector<stw::scl::C_SclString> & orc_CertificatesPath,
                                             const bool oq_OptionAddPemFiles,
                                             const bool oq_OptionAddSecureAuthentication)
{
   QString c_FilterName;
   QString c_DefaultFilename;
   QString c_SelectedFilterName;
   C_SclStringList c_Warnings;
   C_SclString c_Error;
   QString c_Folder;
   QString c_FullPackagePath;
   const C_PuiSvData * const pc_ViewData = C_PuiSvHandler::h_GetInstance()->GetView(this->mu32_ViewIndex);

   tgl_assert(pc_ViewData != NULL);

   if (pc_ViewData != NULL)
   {
      c_DefaultFilename = pc_ViewData->GetName().c_str();
   }
   c_FilterName = C_GtGetText::h_GetText("Security Certificate Package (*");
   c_FilterName += C_OscXceBase::h_GetPackageExtension().c_str();
   c_FilterName += ")";
   c_DefaultFilename += C_GtGetText::h_GetText("_SecurityCertificatePackage");
   c_DefaultFilename += static_cast<QString>(C_OscXceBase::h_GetPackageExtension().c_str());

   c_Folder = C_UsHandler::h_GetInstance()->GetLastKnownSecureCertificatePackagePath();

   // use project path if there is no existing last known path
   if (c_Folder.isEmpty() || (static_cast<QFileInfo>(c_Folder).dir().exists() == false))
   {
      c_Folder = C_PuiProject::h_GetInstance()->GetFolderPath();
   }

   c_FullPackagePath =
      C_OgeWiUtil::h_GetSaveFileName(this, C_GtGetText::h_GetText("Select Directory for Secure Certificate Package"),
                                     c_Folder, c_FilterName, c_DefaultFilename,
                                     QFileDialog::Options(), &c_SelectedFilterName);
   if (!c_FullPackagePath.isEmpty())
   {
      int32_t s32_Return;
      std::vector<C_OscXceUpdatePackageParameters> c_UpdatePackageParameters;
      std::vector<stw::scl::C_SclString> c_UsedCertificatesPath;
      if (oq_OptionAddPemFiles)
      {
         c_UsedCertificatesPath = orc_CertificatesPath;
      }
      if (oq_OptionAddSecureAuthentication)
      {
         c_UpdatePackageParameters.resize(1);
         c_UpdatePackageParameters.at(0).c_AuthenticationKeyPath = orc_PublicKeyPath.toStdString().c_str();
         c_UpdatePackageParameters.at(0).c_Password = orc_Password.toStdString().c_str();
      }
      s32_Return = C_OscXceCreate::h_CreatePackage(
         c_FullPackagePath.toStdString().c_str(), c_UsedCertificatesPath, c_UpdatePackageParameters, c_Warnings,
         c_Error);
      C_UsHandler::h_GetInstance()->SetLastKnownSecureCertificatePackagePath(c_FullPackagePath);
      if (s32_Return == C_NO_ERR)
      {
         C_OgeWiCustomMessage c_MessageResult(this);
         c_MessageResult.SetHeading(C_GtGetText::h_GetText("Create Security Certificate Package"));
         c_MessageResult.SetDescription(C_GtGetText::h_GetText("Security certificate package successfully created. "
                                                               "Do you want to add it to the update package now?"));
         c_MessageResult.SetDetails("Package saved at " +
                                    C_Uti::h_GetLink(c_FullPackagePath, mc_STYLE_GUIDE_COLOR_LINK, c_FullPackagePath));
         c_MessageResult.SetOkButtonText(C_GtGetText::h_GetText("Add to Update Package"));
         c_MessageResult.SetNoButtonText(C_GtGetText::h_GetText("Cancel"));
         if (c_MessageResult.Execute() == C_OgeWiCustomMessage::eOK)
         {
            const QString c_AddPath =
               C_ImpUtil::h_AskUserToSaveRelativePath(this, c_FullPackagePath,
                                                      C_PuiProject::h_GetInstance()->GetFolderPath());
            this->AddNewFile(c_AddPath, false, false);
         }
      }
      else
      {
         C_OgeWiCustomMessage c_MessageResult(this, C_OgeWiCustomMessage::E_Type::eERROR);
         c_MessageResult.SetHeading(C_GtGetText::h_GetText("Create Security Certificate Package"));
         c_MessageResult.SetDescription(C_GtGetText::h_GetText("Could not create security certificate package!"));
         c_MessageResult.SetDetails(C_GtGetText::h_GetText("Error code: ") + QString::number(s32_Return) + "\n" +
                                    C_GtGetText::h_GetText(c_Error.c_str()));
         c_MessageResult.SetCustomMinHeight(180, 250);
         c_MessageResult.Execute();
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Open security settings popup dialog
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_OpenSecuritySettings(void)
{
   // Open the dialog
   {
      const QPointer<C_OgePopUpDialog> c_New = new C_OgePopUpDialog(this, this);
      const C_SyvUpPacSecurityOptionsPopUp * const pc_InfoDialog =
         new C_SyvUpPacSecurityOptionsPopUp(*c_New, this->me_StateSecureAuthentication, this->me_StateDebugger,
                                            this->me_StateTrafficEncryption, this->mc_NodeName);

      //Resize
      c_New->SetSize(QSize(600, 420));

      if (c_New->exec() == static_cast<int32_t>(QDialog::Accepted))
      {
         this->me_StateSecureAuthentication = pc_InfoDialog->GetComboBoxSecState();
         this->me_StateDebugger = pc_InfoDialog->GetComboBoxDebState();
         this->me_StateTrafficEncryption = pc_InfoDialog->GetComboBoxTenState();
      }

      if (c_New != NULL)
      {
         c_New->HideOverlay();
         c_New->deleteLater();
      }
   } //lint !e429  //no memory leak because of the parent of pc_InfoDialog and the Qt memory management

   tgl_assert(C_PuiSvHandler::h_GetInstance()->SetNodeUpdateInformationStates(
                 this->mu32_ViewIndex, this->mu32_NodeIndex,
                 this->me_StateSecureAuthentication, this->me_StateDebugger,
                 this->me_StateTrafficEncryption) == C_NO_ERR);

   // Update UI
   this->m_ShowSecurityStates();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Show security states (debugger, authentication, traffic encryption)

   \param[in]  oq_Visible  Visible
*/
//----------------------------------------------------------------------------------------------------------------------
void C_SyvUpPacNodeWidget::m_ShowSecurityStates(void) const
{
   //lint -e{9042} Warning wanted if new cases are added
   switch (this->me_StateSecureAuthentication)
   {
   case C_OscViewNodeUpdate::eST_SEC_NO_CHANGE:
      this->mpc_Ui->pc_LabelAuth->setText(C_GtGetText::h_GetText("Auth UNKNOWN"));
      break;
   case C_OscViewNodeUpdate::eST_SEC_ACTIVATE:
      this->mpc_Ui->pc_LabelAuth->setText(C_GtGetText::h_GetText("Auth ON"));
      break;
   case C_OscViewNodeUpdate::eST_SEC_DEACTIVATE:
      this->mpc_Ui->pc_LabelAuth->setText(C_GtGetText::h_GetText("Auth OFF"));
      break;
   }

   //lint -e{9042} Warning wanted if new cases are added
   switch (this->me_StateDebugger)
   {
   case C_OscViewNodeUpdate::eST_DEB_NO_CHANGE:
      this->mpc_Ui->pc_LabelDebugger->setText(C_GtGetText::h_GetText("Debugger UNKNOWN"));
      break;
   case C_OscViewNodeUpdate::eST_DEB_ACTIVATE:
      this->mpc_Ui->pc_LabelDebugger->setText(C_GtGetText::h_GetText("Debugger ON"));
      break;
   case C_OscViewNodeUpdate::eST_DEB_DEACTIVATE:
      this->mpc_Ui->pc_LabelDebugger->setText(C_GtGetText::h_GetText("Debugger OFF"));
      break;
   }

   //lint -e{9042} Warning wanted if new cases are added
   switch (this->me_StateTrafficEncryption)
   {
   case C_OscViewNodeUpdate::eST_TEN_NO_CHANGE:
      this->mpc_Ui->pc_LabelTrafficEncryption->setText(C_GtGetText::h_GetText("TrafficEncr UNKNOWN"));
      break;
   case C_OscViewNodeUpdate::eST_TEN_ACTIVATE:
      this->mpc_Ui->pc_LabelTrafficEncryption->setText(C_GtGetText::h_GetText("TrafficEncr ON"));
      break;
   case C_OscViewNodeUpdate::eST_TEN_DEACTIVATE:
      this->mpc_Ui->pc_LabelTrafficEncryption->setText(C_GtGetText::h_GetText("TrafficEncr OFF"));
      break;
   }

   this->mpc_Ui->pc_LabelAuth->setVisible(
      this->me_StateSecureAuthentication != C_OscViewNodeUpdate::eST_SEC_NO_CHANGE);
   this->mpc_Ui->pc_LabelDebugger->setVisible(this->me_StateDebugger != C_OscViewNodeUpdate::eST_DEB_NO_CHANGE);
   this->mpc_Ui->pc_LabelTrafficEncryption->setVisible(
      this->me_StateTrafficEncryption != C_OscViewNodeUpdate::eST_TEN_NO_CHANGE);
}
