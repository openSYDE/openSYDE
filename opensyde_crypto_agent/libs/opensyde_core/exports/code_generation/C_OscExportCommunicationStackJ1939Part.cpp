//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Handle J1939 part of communication stack export

   Handle J1939 part of communication stack export

   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include "precomp_headers.hpp"

#include <algorithm>

#include "stwtypes.hpp"
#include "TglUtils.hpp"
#include "C_OscExportCommunicationStackJ1939Part.hpp"

/* -- Used Namespaces ----------------------------------------------------------------------------------------------- */
using namespace stw::tgl;
using namespace stw::opensyde_core;

/* -- Module Global Constants --------------------------------------------------------------------------------------- */
const stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mhc_PROTOCOL_DEFINITION_VARIABLE_NAME =
   "mat_J1939TpProtocolDefinition";

/* -- Types --------------------------------------------------------------------------------------------------------- */

/* -- Global Variables ---------------------------------------------------------------------------------------------- */

/* -- Module Global Variables --------------------------------------------------------------------------------------- */

/* -- Module Global Function Prototypes ----------------------------------------------------------------------------- */

/* -- Implementation ------------------------------------------------------------------------------------------------ */

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Default constructor

   \param[in]  orc_ComMessage       Com message
   \param[in]  orc_DataPool         Data pool
   \param[in]  ou8_InterfaceIndex   Interface index
   \param[in]  ore_Protocol         Protocol
   \param[in]  ou16_GenCodeVersion  Gen code version
*/
//----------------------------------------------------------------------------------------------------------------------
C_OscExportCommunicationStackJ1939Part::C_OscExportCommunicationStackJ1939Part(
   const C_OscCanMessageContainer & orc_ComMessage, const C_OscNodeDataPool & orc_DataPool,
   const uint8_t ou8_InterfaceIndex, const C_OscCanProtocol::E_Type & ore_Protocol,
   const uint16_t ou16_GenCodeVersion) :
   me_Protocol(ore_Protocol),
   mu16_GenCodeVersion(ou16_GenCodeVersion),
   mu8_InterfaceIndex(ou8_InterfaceIndex),
   mu32_MaxMessageSignalBitCount(64U)
{
   m_InitSignalStringDelimiterMap(orc_ComMessage.c_TxMessages, orc_DataPool, true,
                                  this->mc_TxSignalStringDelimiterMap);
   m_InitSignalStringDelimiterMap(orc_ComMessage.c_RxMessages, orc_DataPool, false,
                                  this->mc_RxSignalStringDelimiterMap);
   m_InitMessagesListPerTransportProtocolForAllProtocols(orc_ComMessage.c_TxMessages,
                                                         mc_MapSourceAddressToTxMessagesTransportProtocolBam,
                                                         mc_MapSourceAddressToTxMessagesTransportProtocolCmdt);
   m_InitMessagesListPerTransportProtocolForAllProtocols(orc_ComMessage.c_RxMessages,
                                                         mc_MapSourceAddressToRxMessagesTransportProtocolBam,
                                                         mc_MapSourceAddressToRxMessagesTransportProtocolCmdt);
   m_InitSourceAddressToMaxDlcMapsForAllProtocols(orc_ComMessage.c_TxMessages, mc_TxMapSourceAddressToMaxDlcBam,
                                                  mc_TxMapSourceAddressToMaxDlcCmdt);
   m_InitSourceAddressToMaxDlcMapsForAllProtocols(orc_ComMessage.c_RxMessages, mc_RxMapSourceAddressToMaxDlcBam,
                                                  mc_RxMapSourceAddressToMaxDlcCmdt);
   m_InitMaxMessageSignalBitCount(orc_ComMessage.c_TxMessages, orc_DataPool, true);
   m_InitMaxMessageSignalBitCount(orc_ComMessage.c_RxMessages, orc_DataPool, false);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create signal arrays

   \param[in,out]  orc_Data   Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::CreateSignalArrays(stw::scl::C_SclStringList & orc_Data) const
{
   if (m_IsExportActive() &&
       ((this->mc_TxSignalStringDelimiterMap.size() > 0UL) || (this->mc_RxSignalStringDelimiterMap.size() > 0UL)))
   {
      orc_Data.Append("");
      orc_Data.Append("///Definition of protocol specific configuration for J1939 signals");
      orc_Data.Append("///Only created for signals that have a non-default configuration (e.g. string signals)");
      mh_CreateSignalArraysForOneDirection(true, this->mc_TxSignalStringDelimiterMap, orc_Data);
      mh_CreateSignalArraysForOneDirection(false, this->mc_RxSignalStringDelimiterMap, orc_Data);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get signal delimiter part

   \param[in]  ou32_MessageIndex    Message index
   \param[in]  ou32_SignalIndex     Signal index
   \param[in]  oq_IsTx              Is tx

   \return
   Signal delimiter part
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::GetSignalDelimiterPart(const uint32_t ou32_MessageIndex,
                                                                                     const uint32_t ou32_SignalIndex,
                                                                                     const bool oq_IsTx) const
{
   stw::scl::C_SclString c_Retval;
   if (oq_IsTx)
   {
      c_Retval = mh_GetSignalDelimiterPartForOneDirection(ou32_MessageIndex, ou32_SignalIndex, oq_IsTx,
                                                          this->mc_TxSignalStringDelimiterMap);
   }
   else
   {
      c_Retval = mh_GetSignalDelimiterPartForOneDirection(ou32_MessageIndex, ou32_SignalIndex, oq_IsTx,
                                                          this->mc_RxSignalStringDelimiterMap);
   }
   return c_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get message array part

   \param[in]  ou32_MessageIndex    Message index
   \param[in]  oq_IsTx              Is tx

   \return
   Message array part
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::GetMessageArrayPart(const uint32_t ou32_MessageIndex,
                                                                                  const bool oq_IsTx) const
{
   stw::scl::C_SclString c_Retval;
   bool q_Found;
   if (oq_IsTx)
   {
      c_Retval = mh_GetMessageArrayPart(ou32_MessageIndex, oq_IsTx,
                                        this->mc_MapSourceAddressToTxMessagesTransportProtocolBam,
                                        C_OscCanUtilJ1939PgInfo::eJTP_BAM, q_Found);
      if (q_Found == false)
      {
         c_Retval = mh_GetMessageArrayPart(ou32_MessageIndex, oq_IsTx,
                                           this->mc_MapSourceAddressToTxMessagesTransportProtocolCmdt,
                                           C_OscCanUtilJ1939PgInfo::eJTP_CMDT, q_Found);
      }
   }
   else
   {
      c_Retval = mh_GetMessageArrayPart(ou32_MessageIndex, oq_IsTx,
                                        this->mc_MapSourceAddressToRxMessagesTransportProtocolBam,
                                        C_OscCanUtilJ1939PgInfo::eJTP_BAM, q_Found);
      if (q_Found == false)
      {
         c_Retval = mh_GetMessageArrayPart(ou32_MessageIndex, oq_IsTx,
                                           this->mc_MapSourceAddressToRxMessagesTransportProtocolCmdt,
                                           C_OscCanUtilJ1939PgInfo::eJTP_CMDT, q_Found);
      }
   }
   return c_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create message arrays

   \param[in,out]  orc_Data   Data
   \param[in]      oq_IsTx    Is tx
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::CreateMessageArrays(stw::scl::C_SclStringList & orc_Data,
                                                                 const bool oq_IsTx) const
{
   if (oq_IsTx)
   {
      m_CreateTxMessageArrays(orc_Data);
   }
   else
   {
      m_CreateRxMessageArrays(orc_Data);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create j1939 specific protocol definition section

   \param[in,out]  orc_Data   Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::CreateJ1939SpecificProtocolDefinitionSection(
   stw::scl::C_SclStringList & orc_Data) const
{
   if ((m_IsExportActive()) && (this->me_Protocol == C_OscCanProtocol::eJ1939))
   {
      orc_Data.Append("///J1939 specific protocol definition");
      orc_Data.Append("");
      mh_CreateJ1939SpecificProtocolDefinitionSectionDefines(orc_Data, C_OscCanUtilJ1939PgInfo::eJTP_BAM,
                                                             this->mc_TxMapSourceAddressToMaxDlcBam,
                                                             this->mc_RxMapSourceAddressToMaxDlcBam);
      mh_CreateJ1939SpecificProtocolDefinitionSectionDefines(orc_Data, C_OscCanUtilJ1939PgInfo::eJTP_CMDT,
                                                             this->mc_TxMapSourceAddressToMaxDlcCmdt,
                                                             this->mc_RxMapSourceAddressToMaxDlcCmdt);
      m_CreateProtocolDefinitionArray(orc_Data);
   }
   if (m_IsExportActive())
   {
      m_AddInternalsDeclaration(orc_Data);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get additional protocol configuration section necessary

   \return
   Flags

   \retval   True    Section necessary
   \retval   False   Section not necessary
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_OscExportCommunicationStackJ1939Part::GetAdditionalProtocolConfigurationSectionNecessary() const
{
   return this->m_IsExportActive();
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Add protocol configuration section

   \param[in,out]  orc_Data   Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::AddProtocolConfigurationSection(stw::scl::C_SclStringList & orc_Data) const
{
   if (this->GetAdditionalProtocolConfigurationSectionNecessary())
   {
      const stw::scl::C_SclString c_InternalLine = "      OSY_COM_PROTOCOL_DEF_INTERNALS_INIT(" +
                                                   stw::scl::C_SclString::IntToStr(this->mu32_MaxMessageSignalBitCount)
                                                   +
                                                   "U),  ///< COMM Stack internals initialization";
      stw::scl::C_SclString c_ProtocolSpecificLine;
      orc_Data.Append(c_InternalLine);
      if (this->me_Protocol == C_OscCanProtocol::eJ1939)
      {
         c_ProtocolSpecificLine = "      &" + mhc_PROTOCOL_DEFINITION_VARIABLE_NAME;
      }
      else
      {
         c_ProtocolSpecificLine = "      NULL";
      }
      c_ProtocolSpecificLine += "  ///< protocol specific definition";
      orc_Data.Append(c_ProtocolSpecificLine);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Init signal string delimiter map

   \param[in]      orc_Messages                    Messages
   \param[in]      orc_DataPool                    Data pool
   \param[in]      oq_IsTx                         Is tx
   \param[in,out]  orc_SignalStringDelimiterMap    Signal string delimiter map
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_InitSignalStringDelimiterMap(
   const std::vector<C_OscCanMessage> & orc_Messages, const C_OscNodeDataPool & orc_DataPool, const bool oq_IsTx,
   C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap)
{
   if (m_IsExportActive())
   {
      const C_OscNodeDataPoolList * const pc_List = C_OscCanProtocol::h_GetComListConst(orc_DataPool,
                                                                                        this->mu8_InterfaceIndex,
                                                                                        oq_IsTx);
      tgl_assert(pc_List != NULL);
      if (pc_List != NULL)
      {
         uint32_t u32_Counter = 0UL;
         for (uint32_t u32_ItMessage = 0UL; u32_ItMessage < orc_Messages.size(); ++u32_ItMessage)
         {
            const C_OscCanMessage &  rc_CurMessage = orc_Messages[u32_ItMessage];
            for (uint32_t u32_ItSignal = 0UL; u32_ItSignal < rc_CurMessage.c_Signals.size(); ++u32_ItSignal)
            {
               const C_OscCanSignal &  rc_CurSignal = rc_CurMessage.c_Signals[u32_ItSignal];
               if (rc_CurSignal.u32_ComDataElementIndex < pc_List->c_Elements.size())
               {
                  const C_OscNodeDataPoolListElement & rc_CurElement =
                     pc_List->c_Elements[rc_CurSignal.u32_ComDataElementIndex];
                  if (rc_CurElement.q_InterpretAsString)
                  {
                     orc_SignalStringDelimiterMap[u32_ItMessage][u32_ItSignal] =
                        std::pair<uint32_t, C_OscCanSignal::E_J1939StringEncodingType>(u32_Counter,
                                                                                       rc_CurSignal.e_J1939StringEncodingType);
                     ++u32_Counter;
                  }
               }
            }
         }
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Is export active

   \return
   Flags

   \retval   True    Export active
   \retval   False   Export inactive
*/
//----------------------------------------------------------------------------------------------------------------------
bool C_OscExportCommunicationStackJ1939Part::m_IsExportActive(void) const
{
   return this->mu16_GenCodeVersion >= 7U;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Count number elements

   \param[in]  orc_SignalStringDelimiterMap  Signal string delimiter map

   \return
   Number elements
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_OscExportCommunicationStackJ1939Part::mh_CountNumberElements(
   const C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap)
{
   uint32_t u32_Count = 0UL;

   for (C_MapMsgIdxSigIdxToStringCounterAndDelimiter::const_iterator c_ItMessage =
           orc_SignalStringDelimiterMap.begin();
        c_ItMessage != orc_SignalStringDelimiterMap.end(); ++c_ItMessage)
   {
      u32_Count += static_cast<uint32_t>(c_ItMessage->second.size());
   }
   return u32_Count;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Count number elements

   \param[in]  orc_MapSourceAddressToMessagesPerTransportProtocol    Map source address to messages per transport protocol

   \return
   Number elements
*/
//----------------------------------------------------------------------------------------------------------------------
uint32_t C_OscExportCommunicationStackJ1939Part::mh_CountNumberElements(
   const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesPerTransportProtocol)
{
   uint32_t u32_Count = 0UL;

   for (C_MapSourceAddressToMessageInfo::const_iterator c_ItSourceAddress =
           orc_MapSourceAddressToMessagesPerTransportProtocol.begin();
        c_ItSourceAddress != orc_MapSourceAddressToMessagesPerTransportProtocol.end(); ++c_ItSourceAddress)
   {
      u32_Count += static_cast<uint32_t>(c_ItSourceAddress->second.size());
   }
   return u32_Count;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get signal delimiter part for one direction

   \param[in]  ou32_MessageIndex             Message index
   \param[in]  ou32_SignalIndex              Signal index
   \param[in]  oq_IsTx                       Is tx
   \param[in]  orc_SignalStringDelimiterMap  Signal string delimiter map

   \return
   Signal delimiter part for one direction
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetSignalDelimiterPartForOneDirection(
   const uint32_t ou32_MessageIndex, const uint32_t ou32_SignalIndex, const bool oq_IsTx,
   const C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap)
{
   stw::scl::C_SclString c_Retval = "NULL";
   const C_MapMsgIdxSigIdxToStringCounterAndDelimiter::const_iterator c_ItMessage =
      orc_SignalStringDelimiterMap.find(ou32_MessageIndex);
   if (c_ItMessage != orc_SignalStringDelimiterMap.end())
   {
      const std::map<uint32_t,
                     std::pair<uint32_t,
                               C_OscCanSignal::E_J1939StringEncodingType> >::const_iterator c_ItSignal =
         c_ItMessage->second.find(ou32_SignalIndex);
      if (c_ItSignal != c_ItMessage->second.end())
      {
         c_Retval = "&" + mh_GetSignalArrayElementNameForOneDirection(oq_IsTx) + "[" + stw::scl::C_SclString::IntToStr(
            c_ItSignal->second.first) + "]";
      }
   }
   return c_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get signal array element name for one direction

   \param[in]  oq_IsTx  Is tx

   \return
   Signal array element name for one direction
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetSignalArrayElementNameForOneDirection(
   const bool oq_IsTx)
{
   return oq_IsTx ? "mat_J1939TxSignals" : "mat_J1939RxSignals";
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get message array element name for one direction

   \param[in]  oq_IsTx        Is tx
   \param[in]  oe_Protocol    Protocol

   \return
   Message array element name for one direction
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetMessageArrayElementNameForOneDirection(
   const bool oq_IsTx, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_Protocol)
{
   stw::scl::C_SclString c_Retval;
   if (oq_IsTx)
   {
      c_Retval = "mat_J1939TpMessagesTx";
   }
   else
   {
      if (oe_Protocol == C_OscCanUtilJ1939PgInfo::eJTP_BAM)
      {
         c_Retval = "mat_J1939TpMessagesRxBam";
      }
      else if (oe_Protocol == C_OscCanUtilJ1939PgInfo::eJTP_CMDT)
      {
         c_Retval = "mat_J1939TpMessagesRxCmdt";
      }
      else
      {
         tgl_assert(false);
      }
   }
   return c_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get message define element name for one direction

   \param[in]  oq_IsTx        Is tx
   \param[in]  oe_Protocol    Protocol

   \return
   Message define element name for one direction
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetMessageDefineElementNameForOneDirection(
   const bool oq_IsTx, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_Protocol)
{
   const stw::scl::C_SclString c_Retval = "OSY_COM_J1939_" + mh_GetProtocolAsString(oe_Protocol) + "_" +
                                          mh_GetTxRxString(oq_IsTx);

   return c_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Init messages list per transport protocol for all protocols

   \param[in]      orc_Messages                                                  Messages
   \param[in,out]  orc_MapSourceAddressToMessagesListPerTransportProtocolBam     Map source address to messages list per transport protocol bam
   \param[in,out]  orc_MapSourceAddressToMessagesListPerTransportProtocolCmdt    Map source address to messages list per transport protocol cmdt
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_InitMessagesListPerTransportProtocolForAllProtocols(
   const std::vector<C_OscCanMessage> & orc_Messages,
   C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesListPerTransportProtocolBam,
   C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesListPerTransportProtocolCmdt)
const
{
   uint32_t u32_NotNoneTpCounter = 0UL;

   m_InitMessagesListPerTransportProtocol(orc_Messages, orc_MapSourceAddressToMessagesListPerTransportProtocolBam,
                                          C_OscCanUtilJ1939PgInfo::eJTP_BAM, u32_NotNoneTpCounter);
   m_InitMessagesListPerTransportProtocol(orc_Messages, orc_MapSourceAddressToMessagesListPerTransportProtocolCmdt,
                                          C_OscCanUtilJ1939PgInfo::eJTP_CMDT, u32_NotNoneTpCounter);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Init source address to max dlc maps for all protocols

   \param[in]      orc_Messages                       Messages
   \param[in,out]  orc_SourceAddressToMaxDlcMapBam    Source address to max dlc map bam
   \param[in,out]  orc_SourceAddressToMaxDlcMapCmdt   Source address to max dlc map cmdt
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_InitSourceAddressToMaxDlcMapsForAllProtocols(
   const std::vector<C_OscCanMessage> & orc_Messages, std::map<uint8_t,
                                                               uint16_t> & orc_SourceAddressToMaxDlcMapBam,
   std::map<uint8_t,
            uint16_t> & orc_SourceAddressToMaxDlcMapCmdt)
const
{
   m_InitSourceAddressToMaxDlcMap(orc_Messages, orc_SourceAddressToMaxDlcMapBam, C_OscCanUtilJ1939PgInfo::eJTP_BAM);
   m_InitSourceAddressToMaxDlcMap(orc_Messages, orc_SourceAddressToMaxDlcMapCmdt, C_OscCanUtilJ1939PgInfo::eJTP_CMDT);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create signal arrays for one direction

   \param[in]      oq_IsTx                         Is tx
   \param[in]      orc_SignalStringDelimiterMap    Signal string delimiter map
   \param[in,out]  orc_Data                        Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::mh_CreateSignalArraysForOneDirection(const bool oq_IsTx,
                                                                                  const C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap,
                                                                                  stw::scl::C_SclStringList & orc_Data)
{
   if (orc_SignalStringDelimiterMap.size() > 0UL)
   {
      const uint32_t u32_Count = mh_CountNumberElements(orc_SignalStringDelimiterMap);
      const stw::scl::C_SclString c_VarName = mh_GetSignalArrayElementNameForOneDirection(oq_IsTx);
      const stw::scl::C_SclString c_DeclLine = "static const T_osy_com_j1939_signal_definition " + c_VarName + "[" +
                                               stw::scl::C_SclString::IntToStr(u32_Count) + "] =";
      stw::scl::C_SclString c_Entry;
      orc_Data.Append(c_DeclLine);
      orc_Data.Append("{");
      for (C_MapMsgIdxSigIdxToStringCounterAndDelimiter::const_iterator c_ItMessage =
              orc_SignalStringDelimiterMap.begin();
           c_ItMessage != orc_SignalStringDelimiterMap.end(); ++c_ItMessage)
      {
         for (std::map<uint32_t,
                       std::pair<uint32_t,
                                 C_OscCanSignal::E_J1939StringEncodingType> >::const_iterator c_ItSignal =
                 c_ItMessage->second.begin();
              c_ItSignal != c_ItMessage->second.end(); ++c_ItSignal)
         {
            stw::scl::C_SclString c_EntryValue;
            switch (c_ItSignal->second.second)
            {
            case C_OscCanSignal::eJ1939_STR_ENC_STRING_DELIMITER:
               c_EntryValue = "OSY_COM_J1939_SIG_TYPE_STRING_ASTERISK_TERMINATED";
               break;
            case C_OscCanSignal::eJ1939_STR_ENC_ASCII:
            default:
               c_EntryValue = "OSY_COM_J1939_SIG_TYPE_FIXED_LENGTH";
               break;
            }
            if (c_Entry.IsEmpty() == false)
            {
               c_Entry += ",";
               orc_Data.Append(c_Entry);
            }
            c_Entry = "   { " + c_EntryValue + " }";
         }
      }
      orc_Data.Append(c_Entry);
      orc_Data.Append("};");
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Init messages list per transport protocol

   \param[in]      orc_Messages                                            Messages
   \param[in,out]  orc_MapSourceAddressToMessagesListPerTransportProtocol  Map source address to messages list per transport protocol
   \param[in]      oe_TransportProtocol                                    Transport protocol
   \param[out]     oru32_NotNoneTpCounter                                  Not none tp counter
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_InitMessagesListPerTransportProtocol(
   const std::vector<C_OscCanMessage> & orc_Messages,
   C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesListPerTransportProtocol,
   const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol,
   uint32_t & oru32_NotNoneTpCounter) const
{
   if (m_IsExportActive())
   {
      for (uint32_t u32_ItMessage = 0UL; u32_ItMessage < orc_Messages.size(); ++u32_ItMessage)
      {
         const C_OscCanMessage &  rc_CurMessage = orc_Messages[u32_ItMessage];
         C_OscCanUtilJ1939PgInfo c_PgInfo;
         C_OscCanUtil::h_GetJ1939PgInfoFromCanIdAndDlc(rc_CurMessage.u32_CanId, rc_CurMessage.u16_Dlc, c_PgInfo);
         if (c_PgInfo.e_TransportProtocol == oe_TransportProtocol)
         {
            const C_OscExportCommStackJ1939MsgDataPart c_NewEntry(u32_ItMessage, oru32_NotNoneTpCounter);
            orc_MapSourceAddressToMessagesListPerTransportProtocol[c_PgInfo.u8_SourceAddress].push_back(c_NewEntry);
            ++oru32_NotNoneTpCounter;
         }
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Init source address to max dlc map

   \param[in]      orc_Messages                    Messages
   \param[in,out]  orc_SourceAddressToMaxDlcMap    Source address to max dlc map
   \param[in]      oe_TransportProtocol            Transport protocol
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_InitSourceAddressToMaxDlcMap(
   const std::vector<C_OscCanMessage> & orc_Messages, std::map<uint8_t,
                                                               uint16_t> & orc_SourceAddressToMaxDlcMap,
   const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol) const
{
   if (m_IsExportActive())
   {
      for (uint32_t u32_ItMessage = 0UL; u32_ItMessage < orc_Messages.size(); ++u32_ItMessage)
      {
         const C_OscCanMessage &  rc_CurMessage = orc_Messages[u32_ItMessage];
         C_OscCanUtilJ1939PgInfo c_PgInfo;
         C_OscCanUtil::h_GetJ1939PgInfoFromCanIdAndDlc(rc_CurMessage.u32_CanId, rc_CurMessage.u16_Dlc, c_PgInfo);
         if (c_PgInfo.e_TransportProtocol == oe_TransportProtocol)
         {
            const std::map<uint8_t,
                           uint16_t>::const_iterator c_It =
               orc_SourceAddressToMaxDlcMap.find(c_PgInfo.u8_SourceAddress);
            if (c_It != orc_SourceAddressToMaxDlcMap.end())
            {
               orc_SourceAddressToMaxDlcMap[c_PgInfo.u8_SourceAddress] = std::max(rc_CurMessage.u16_Dlc,
                                                                                  orc_SourceAddressToMaxDlcMap[c_PgInfo.
                                                                                                               u8_SourceAddress]);
            }
            else
            {
               orc_SourceAddressToMaxDlcMap[c_PgInfo.u8_SourceAddress] =
                  std::max(rc_CurMessage.u16_Dlc, static_cast<uint16_t>(8U));
            }
         }
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Init max message signal bit count

   \param[in]  orc_Messages   Messages
   \param[in]  orc_DataPool   Data pool
   \param[in]  oq_IsTx        Is tx
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_InitMaxMessageSignalBitCount(
   const std::vector<C_OscCanMessage> & orc_Messages, const C_OscNodeDataPool & orc_DataPool, const bool oq_IsTx)
{
   if (m_IsExportActive())
   {
      const C_OscNodeDataPoolList * const pc_List = C_OscCanProtocol::h_GetComListConst(orc_DataPool,
                                                                                        this->mu8_InterfaceIndex,
                                                                                        oq_IsTx);
      tgl_assert(pc_List != NULL);
      if (pc_List != NULL)
      {
         for (uint32_t u32_ItMessage = 0UL; u32_ItMessage < orc_Messages.size(); ++u32_ItMessage)
         {
            const C_OscCanMessage &  rc_CurMessage = orc_Messages[u32_ItMessage];
            if (rc_CurMessage.u16_Dlc > 8U)
            {
               uint32_t u32_SumMessage = 0UL;
               for (uint32_t u32_ItSignal = 0UL; u32_ItSignal < rc_CurMessage.c_Signals.size(); ++u32_ItSignal)
               {
                  const C_OscCanSignal &  rc_CurSignal = rc_CurMessage.c_Signals[u32_ItSignal];
                  if (rc_CurSignal.u32_ComDataElementIndex < pc_List->c_Elements.size())
                  {
                     const C_OscNodeDataPoolListElement & rc_CurElement =
                        pc_List->c_Elements[rc_CurSignal.u32_ComDataElementIndex];
                     u32_SumMessage += rc_CurElement.GetSizeByte() * 8UL;
                  }
               }
               this->mu32_MaxMessageSignalBitCount = std::max(this->mu32_MaxMessageSignalBitCount, u32_SumMessage);
            }
         }
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create message array entries for one transport protocol

   \param[in]      orc_MapSourceAddressToMessagesTransportProtocolMap   Map source address to messages transport protocol map
   \param[in,out]  orc_LastEntry                                        Last entry
   \param[in]      oe_TransportProtocol                                 Transport protocol
   \param[in,out]  orc_Data                                             Data
   \param[in]      oq_AppendLastEntry                                   Append last entry
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::mh_CreateMessageArrayEntriesForOneTransportProtocol(
   const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesTransportProtocolMap,
   stw::scl::C_SclString & orc_LastEntry, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol,
   stw::scl::C_SclStringList & orc_Data, const bool oq_AppendLastEntry)
{
   uint32_t u32_Counter = 0UL;

   for (C_MapSourceAddressToMessageInfo::const_iterator c_ItMapSourceAddressToMessages =
           orc_MapSourceAddressToMessagesTransportProtocolMap.begin();
        c_ItMapSourceAddressToMessages != orc_MapSourceAddressToMessagesTransportProtocolMap.end();
        ++c_ItMapSourceAddressToMessages)
   {
      for (std::list<C_OscExportCommStackJ1939MsgDataPart>::const_iterator c_ItMessage =
              c_ItMapSourceAddressToMessages->second.begin();
           c_ItMessage != c_ItMapSourceAddressToMessages->second.end(); ++c_ItMessage)
      {
         stw::scl::C_SclString c_ProtocolString;
         if (orc_LastEntry.IsEmpty() == false)
         {
            orc_LastEntry += ",";
            orc_Data.Append(orc_LastEntry);
         }
         if (oe_TransportProtocol == C_OscCanUtilJ1939PgInfo::eJTP_BAM)
         {
            c_ProtocolString = "OSY_COM_J1939_TP_TYPE_BAM";
         }
         else if (oe_TransportProtocol == C_OscCanUtilJ1939PgInfo::eJTP_CMDT)
         {
            c_ProtocolString = "OSY_COM_J1939_TP_TYPE_CMDT";
         }
         else
         {
            tgl_assert(false);
         }
         orc_LastEntry = "   { " + c_ProtocolString + ", " +
                         stw::scl::C_SclString::IntToStr(u32_Counter) +
                         "U, " + stw::scl::C_SclString::IntToStr(c_ItMessage->GetMessageIndex()) + "U }";
      }
      ++u32_Counter;
   }
   if (oq_AppendLastEntry)
   {
      if (orc_LastEntry.IsEmpty() == false)
      {
         orc_Data.Append(orc_LastEntry);
      }
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create tx message arrays

   \param[in,out]  orc_Data   Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_CreateTxMessageArrays(stw::scl::C_SclStringList & orc_Data) const
{
   const uint32_t u32_TotalCount =
      mh_CountNumberElements(mc_MapSourceAddressToTxMessagesTransportProtocolBam) +
      mh_CountNumberElements(mc_MapSourceAddressToTxMessagesTransportProtocolCmdt);

   if (u32_TotalCount > 0UL)
   {
      stw::scl::C_SclString c_LastEntry;
      const stw::scl::C_SclString c_DeclareLine = "static const T_osy_com_j1939_tp_message_definition " +
                                                  mh_GetMessageArrayElementNameForOneDirection(true,
                                                                                               C_OscCanUtilJ1939PgInfo::eJTP_NONE)
                                                  +
                                                  "[" +
                                                  stw::scl::C_SclString::IntToStr(u32_TotalCount) +
                                                  "] =";
      orc_Data.Append("///Tx J1939 specific message definitions in case of a transport protocol (BAM or CMDT)");
      orc_Data.Append(c_DeclareLine);
      orc_Data.Append("{");
      mh_CreateMessageArrayEntriesForOneTransportProtocol(mc_MapSourceAddressToTxMessagesTransportProtocolBam,
                                                          c_LastEntry,
                                                          C_OscCanUtilJ1939PgInfo::eJTP_BAM,
                                                          orc_Data, false);
      mh_CreateMessageArrayEntriesForOneTransportProtocol(mc_MapSourceAddressToTxMessagesTransportProtocolCmdt,
                                                          c_LastEntry,
                                                          C_OscCanUtilJ1939PgInfo::eJTP_CMDT,
                                                          orc_Data, true);
      orc_Data.Append("};");
      orc_Data.Append("");
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create rx message arrays

   \param[in,out]  orc_Data   Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_CreateRxMessageArrays(stw::scl::C_SclStringList & orc_Data) const
{
   const uint32_t u32_TotalCount =
      static_cast<uint32_t>(mc_MapSourceAddressToRxMessagesTransportProtocolBam.size() +
                            mc_MapSourceAddressToRxMessagesTransportProtocolCmdt.size());

   if (u32_TotalCount > 0UL)
   {
      orc_Data.Append("///Rx J1939 specific message definitions in case of a transport protocol");
      orc_Data.Append(
         "///RX is separated into BAM and CMDT because a sorted list is needed for the RX handler to find the correct");
      orc_Data.Append("/// configuration");
      mh_CreateRxMessageArrayForOneTransportProtocol(orc_Data, C_OscCanUtilJ1939PgInfo::eJTP_BAM,
                                                     mc_MapSourceAddressToRxMessagesTransportProtocolBam);
      mh_CreateRxMessageArrayForOneTransportProtocol(orc_Data, C_OscCanUtilJ1939PgInfo::eJTP_CMDT,
                                                     mc_MapSourceAddressToRxMessagesTransportProtocolCmdt);
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create rx message array for one transport protocol

   \param[in,out]  orc_Data                                             Data
   \param[in]      oe_TransportProtocol                                 Transport protocol
   \param[in]      orc_MapSourceAddressToMessagesTransportProtocolMap   Map source address to messages transport protocol map
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::mh_CreateRxMessageArrayForOneTransportProtocol(
   stw::scl::C_SclStringList & orc_Data, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol,
   const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesTransportProtocolMap)
{
   if (orc_MapSourceAddressToMessagesTransportProtocolMap.size() > 0UL)
   {
      stw::scl::C_SclString c_LastEntry;
      const stw::scl::C_SclString c_DeclareLine = "static const T_osy_com_j1939_tp_message_definition " +
                                                  mh_GetMessageArrayElementNameForOneDirection(false,
                                                                                               oe_TransportProtocol)
                                                  +
                                                  "[" +
                                                  stw::scl::C_SclString::IntToStr(mh_CountNumberElements(
                                                                                     orc_MapSourceAddressToMessagesTransportProtocolMap))
                                                  +
                                                  "] =";
      orc_Data.Append(c_DeclareLine);
      orc_Data.Append("{");
      mh_CreateMessageArrayEntriesForOneTransportProtocol(orc_MapSourceAddressToMessagesTransportProtocolMap,
                                                          c_LastEntry,
                                                          oe_TransportProtocol,
                                                          orc_Data, true);
      orc_Data.Append("};");
      orc_Data.Append("");
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get message array part

   \param[in]   ou32_MessageIndex                                 Message index
   \param[in]   oq_IsTx                                           Is tx
   \param[in]   orc_MapSourceAddressToMessagesTransportProtocol   Map source address to messages transport protocol
   \param[in]   oe_TransportProtocol                              Transport protocol
   \param[out]  orq_Found                                         Found

   \return
   Message array part
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetMessageArrayPart(const uint32_t ou32_MessageIndex,
                                                                                     const bool oq_IsTx,
                                                                                     const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesTransportProtocol, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol,
                                                                                     bool & orq_Found)
{
   stw::scl::C_SclString c_Retval = "NULL";
   orq_Found = false;
   uint32_t u32_Counter = 0UL;
   for (C_MapSourceAddressToMessageInfo::const_iterator c_ItMapSourceAddressToMessages =
           orc_MapSourceAddressToMessagesTransportProtocol.begin();
        (c_ItMapSourceAddressToMessages != orc_MapSourceAddressToMessagesTransportProtocol.end()) &&
        (orq_Found == false);
        ++c_ItMapSourceAddressToMessages)
   {
      for (std::list<C_OscExportCommStackJ1939MsgDataPart>::const_iterator c_It =
              c_ItMapSourceAddressToMessages->second.begin();
           (c_It != c_ItMapSourceAddressToMessages->second.end()) && (orq_Found == false); ++c_It)
      {
         if (c_It->GetMessageIndex() == ou32_MessageIndex)
         {
            const uint32_t u32_Index = oq_IsTx ? c_It->GetNonDlc8Counter() : u32_Counter;
            c_Retval = "&" +
                       mh_GetMessageArrayElementNameForOneDirection(oq_IsTx, oe_TransportProtocol) + "[" +
                       stw::scl::C_SclString::IntToStr(u32_Index) + "]";
            orq_Found = true;
         }
         else
         {
            ++u32_Counter;
         }
      }
   }
   return c_Retval;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create j1939 specific protocol definition section defines

   \param[in,out]  orc_Data                        Data
   \param[in]      oe_TransportProtocol            Transport protocol
   \param[in]      orc_TxMapSourceAddressToMaxDlc  Tx map source address to max dlc
   \param[in]      orc_RxMapSourceAddressToMaxDlc  Rx map source address to max dlc
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::mh_CreateJ1939SpecificProtocolDefinitionSectionDefines(
   stw::scl::C_SclStringList & orc_Data, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol,
   const std::map<uint8_t, uint16_t> & orc_TxMapSourceAddressToMaxDlc, const std::map<uint8_t,
                                                                                      uint16_t> & orc_RxMapSourceAddressToMaxDlc)
{
   mh_CreateJ1939SpecificProtocolDefinitionSectionDefineEntries(orc_Data,
                                                                orc_TxMapSourceAddressToMaxDlc,
                                                                true, oe_TransportProtocol);
   mh_CreateJ1939SpecificProtocolDefinitionSectionDefineEntries(orc_Data,
                                                                orc_RxMapSourceAddressToMaxDlc,
                                                                false, oe_TransportProtocol);
   if (orc_TxMapSourceAddressToMaxDlc.size() > 0UL)
   {
      const stw::scl::C_SclString c_LastDefineTx =
         mh_GetSectionEndString(true, orc_TxMapSourceAddressToMaxDlc, oe_TransportProtocol);
      orc_Data.Append(c_LastDefineTx);
   }
   if (orc_RxMapSourceAddressToMaxDlc.size() > 0UL)
   {
      const stw::scl::C_SclString c_LastDefineRx =
         mh_GetSectionEndString(false, orc_RxMapSourceAddressToMaxDlc, oe_TransportProtocol);
      orc_Data.Append(c_LastDefineRx);
   }
   orc_Data.Append("");
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create j1939 specific protocol definition bam section define entries

   \param[in,out]  orc_Data                                       Data
   \param[in]      orc_MapTransportProtocolSourceAddressToMaxDlc  Map transport protocol source address to max dlc
   \param[in]      oq_IsTx                                        Is tx
   \param[in]      oe_TransportProtocol                           Transport protocol
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::mh_CreateJ1939SpecificProtocolDefinitionSectionDefineEntries(
   stw::scl::C_SclStringList & orc_Data, const std::map<uint8_t,
                                                        uint16_t> & orc_MapTransportProtocolSourceAddressToMaxDlc,
   const bool oq_IsTx,
   const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol)
{
   if (orc_MapTransportProtocolSourceAddressToMaxDlc.size() > 0UL)
   {
      stw::scl::C_SclString c_Description;
      const stw::scl::C_SclString c_ProtocolName = mh_GetProtocolAsString(oe_TransportProtocol);
      stw::scl::C_SclString c_DefineStart = "#define " + mh_GetMessageDefineElementNameForOneDirection(oq_IsTx,
                                                                                                       oe_TransportProtocol)
                                            +
                                            "(";
      c_DefineStart += "DIRECTION, ENTRY) \\";

      c_Description = "///" + c_ProtocolName + " " + mh_GetTxRxString(oq_IsTx) + " configuration";
      orc_Data.Append(c_Description);
      orc_Data.Append(c_DefineStart);
      mh_CreateDefineEntries(orc_Data, orc_MapTransportProtocolSourceAddressToMaxDlc);
      orc_Data.Append("");
   }
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create define entries

   \param[in,out]  orc_Data                                       Data
   \param[in]      orc_MapTransportProtocolSourceAddressToMaxDlc  Map transport protocol source address to max dlc
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::mh_CreateDefineEntries(stw::scl::C_SclStringList & orc_Data,
                                                                    const std::map<uint8_t,
                                                                                   uint16_t> & orc_MapTransportProtocolSourceAddressToMaxDlc)
{
   stw::scl::C_SclString c_Entry;
   uint32_t u32_Counter = 0UL;
   for (std::map<uint8_t, uint16_t>::const_iterator c_It = orc_MapTransportProtocolSourceAddressToMaxDlc.begin();
        c_It != orc_MapTransportProtocolSourceAddressToMaxDlc.end(); ++c_It)
   {
      if (c_Entry.IsEmpty() == false)
      {
         c_Entry += " \\";
         orc_Data.Append(c_Entry);
      }
      c_Entry = "   ENTRY(";
      c_Entry += "DIRECTION, ";
      c_Entry += stw::scl::C_SclString::IntToStr(u32_Counter) + ", ";
      ++u32_Counter;
      c_Entry += "0x" + stw::scl::C_SclString::IntToHex(c_It->first, 2) + "U, ";
      c_Entry += stw::scl::C_SclString::IntToStr(c_It->second) + "U)";
   }
   orc_Data.Append(c_Entry);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get tx rx string

   \param[in]  oq_IsTx  Is tx

   \return
   Tx rx string
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetTxRxString(const bool oq_IsTx)
{
   return oq_IsTx ? "TX" : "RX";
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get section end string

   \param[in]  oq_IsTx                             Is tx
   \param[in]  orc_MapSourceAddressToMaxDlcCmdt    Map source address to max dlc cmdt
   \param[in]  oe_TransportProtocol                Transport protocol

   \return
   Section end string
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetSectionEndString(const bool oq_IsTx,
                                                                                     const std::map<uint8_t,
                                                                                                    uint16_t> & orc_MapSourceAddressToMaxDlcCmdt,
                                                                                     const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol)
{
   stw::scl::C_SclString c_LastDefine;
   c_LastDefine = "OSY_COM_J1939_";
   c_LastDefine += mh_GetProtocolAsString(oe_TransportProtocol);
   c_LastDefine += "_CONFIGS_DEFINE(";
   c_LastDefine += mh_GetTxRxString(oq_IsTx);
   c_LastDefine += ", ";
   c_LastDefine += mh_GetMessageDefineElementNameForOneDirection(oq_IsTx, oe_TransportProtocol);
   c_LastDefine += ", ";
   c_LastDefine += stw::scl::C_SclString::IntToStr(orc_MapSourceAddressToMaxDlcCmdt.size());
   c_LastDefine += "U);";
   return c_LastDefine;
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Create protocol definition array

   \param[in,out]  orc_Data   Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_CreateProtocolDefinitionArray(stw::scl::C_SclStringList & orc_Data) const
{
   const stw::scl::C_SclString c_DeclareLine = "static const T_osy_com_j1939_tp_protocol_definition " +
                                               mhc_PROTOCOL_DEFINITION_VARIABLE_NAME + " =";

   orc_Data.Append(c_DeclareLine);
   orc_Data.Append("{");
   orc_Data.Append("   /// BAM Rx transport protocol message configuration");
   mh_HandleProtocolDefinitionArrayEntry(orc_Data, "OSY_COM_J1939_BAM_MESSAGE_DEFINITIONS_INIT",
                                         "OSY_COM_J1939_BAM_MESSAGE_DEFINITIONS_INIT_NO_MESSAGES", mh_CountNumberElements(
                                            this->mc_MapSourceAddressToRxMessagesTransportProtocolBam), true);
   orc_Data.Append("   /// CMDT Rx transport protocol message configuration");
   mh_HandleProtocolDefinitionArrayEntry(orc_Data, "OSY_COM_J1939_CMDT_MESSAGE_DEFINITIONS_INIT",
                                         "OSY_COM_J1939_CMDT_MESSAGE_DEFINITIONS_INIT_NO_MESSAGES",
                                         mh_CountNumberElements(this->
                                                                mc_MapSourceAddressToRxMessagesTransportProtocolCmdt),
                                         true);
   orc_Data.Append("");
   orc_Data.Append("   ///CMDT configuration");
   mh_HandleProtocolDefinitionArrayEntry(orc_Data, "OSY_COM_J1939_CMDT_TX_CONFIGS_INIT",
                                         "OSY_COM_J1939_CMDT_TX_CONFIGS_INIT_NO_MESSAGES",
                                         static_cast<uint32_t>(this->mc_TxMapSourceAddressToMaxDlcCmdt.size()), true);
   mh_HandleProtocolDefinitionArrayEntry(orc_Data, "OSY_COM_J1939_CMDT_RX_CONFIGS_INIT",
                                         "OSY_COM_J1939_CMDT_RX_CONFIGS_INIT_NO_MESSAGES",
                                         static_cast<uint32_t>(this->mc_RxMapSourceAddressToMaxDlcCmdt.size()), true);
   orc_Data.Append("");
   orc_Data.Append("   ///BAM configuration");
   mh_HandleProtocolDefinitionArrayEntry(orc_Data, "OSY_COM_J1939_BAM_TX_CONFIGS_INIT",
                                         "OSY_COM_J1939_BAM_TX_CONFIGS_INIT_NO_MESSAGES",
                                         static_cast<uint32_t>(this->mc_TxMapSourceAddressToMaxDlcBam.size()), true);
   mh_HandleProtocolDefinitionArrayEntry(orc_Data, "OSY_COM_J1939_BAM_RX_CONFIGS_INIT",
                                         "OSY_COM_J1939_BAM_RX_CONFIGS_INIT_NO_MESSAGES",
                                         static_cast<uint32_t>(this->mc_RxMapSourceAddressToMaxDlcBam.size()), false);
   orc_Data.Append("};");
   orc_Data.Append("");
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Handle protocol definition array entry

   \param[in,out]  orc_Data               Data
   \param[in]      orc_DefineIfContent    Define if content
   \param[in]      orc_DefineIfNoContent  Define if no content
   \param[in]      ou32_Count             Count
   \param[in]      oq_AppendComma         Append comma
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::mh_HandleProtocolDefinitionArrayEntry(stw::scl::C_SclStringList & orc_Data,
                                                                                   const stw::scl::C_SclString & orc_DefineIfContent, const stw::scl::C_SclString & orc_DefineIfNoContent, const uint32_t ou32_Count,
                                                                                   const bool oq_AppendComma)
{
   stw::scl::C_SclString c_Line;
   if (ou32_Count > 0UL)
   {
      c_Line = "   " + orc_DefineIfContent + "(" + stw::scl::C_SclString::IntToStr(ou32_Count) + "U)";
   }
   else
   {
      c_Line = "   " + orc_DefineIfNoContent;
   }
   if (oq_AppendComma)
   {
      c_Line += ",";
   }
   orc_Data.Append(c_Line);
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Add internals declaration

   \param[in,out]  orc_Data   Data
*/
//----------------------------------------------------------------------------------------------------------------------
void C_OscExportCommunicationStackJ1939Part::m_AddInternalsDeclaration(stw::scl::C_SclStringList & orc_Data) const
{
   const stw::scl::C_SclString c_DeclareLine = "OSY_COM_PROTOCOL_DEF_INTERNALS_DECL(" +
                                               stw::scl::C_SclString::IntToStr(this->mu32_MaxMessageSignalBitCount) +
                                               "U)";

   orc_Data.Append("///COMM stack internals");

   orc_Data.Append(c_DeclareLine);
   orc_Data.Append("");
}

//----------------------------------------------------------------------------------------------------------------------
/*! \brief  Get protocol as string

   \param[in]  oe_TransportProtocol    Transport protocol

   \return
   Protocol as string
*/
//----------------------------------------------------------------------------------------------------------------------
stw::scl::C_SclString C_OscExportCommunicationStackJ1939Part::mh_GetProtocolAsString(
   const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol)
{
   stw::scl::C_SclString c_Retval;
   if (oe_TransportProtocol == C_OscCanUtilJ1939PgInfo::eJTP_CMDT)
   {
      c_Retval = "CMDT";
   }
   else if (oe_TransportProtocol == C_OscCanUtilJ1939PgInfo::eJTP_BAM)
   {
      c_Retval = "BAM";
   }
   else
   {
      tgl_assert(false);
   }
   return c_Retval;
}
