//----------------------------------------------------------------------------------------------------------------------
/*!
   \file
   \brief       Handle J1939 part of communication stack export
   \copyright   Copyright 2026 Sensor-Technik Wiedemann GmbH. All rights reserved.
*/
//----------------------------------------------------------------------------------------------------------------------
#ifndef C_OSCEXPORTCOMMUNICATIONSTACKJ1939PART_HPP
#define C_OSCEXPORTCOMMUNICATIONSTACKJ1939PART_HPP

/* -- Includes ------------------------------------------------------------------------------------------------------ */
#include <map>

#include "C_OscCanUtil.hpp"
#include "C_SclStringList.hpp"
#include "C_OscCanProtocol.hpp"
#include "C_OscExportCommStackJ1939MsgDataPart.hpp"

/* -- Namespace ----------------------------------------------------------------------------------------------------- */
namespace stw
{
namespace opensyde_core
{
/* -- Global Constants ---------------------------------------------------------------------------------------------- */

/* -- Types --------------------------------------------------------------------------------------------------------- */

class C_OscExportCommunicationStackJ1939Part
{
public:
   C_OscExportCommunicationStackJ1939Part(const C_OscCanMessageContainer & orc_ComMessage,
                                          const C_OscNodeDataPool & orc_DataPool, const uint8_t ou8_InterfaceIndex,
                                          const C_OscCanProtocol::E_Type & ore_Protocol,
                                          const uint16_t ou16_GenCodeVersion);

   void CreateSignalArrays(stw::scl::C_SclStringList & orc_Data) const;
   stw::scl::C_SclString GetSignalDelimiterPart(const uint32_t ou32_MessageIndex, const uint32_t ou32_SignalIndex,
                                                const bool oq_IsTx) const;
   stw::scl::C_SclString GetMessageArrayPart(const uint32_t ou32_MessageIndex, const bool oq_IsTx) const;
   void CreateMessageArrays(stw::scl::C_SclStringList & orc_Data, const bool oq_IsTx) const;
   void CreateJ1939SpecificProtocolDefinitionSection(stw::scl::C_SclStringList & orc_Data) const;
   bool GetAdditionalProtocolConfigurationSectionNecessary(void) const;
   void AddProtocolConfigurationSection(stw::scl::C_SclStringList & orc_Data) const;

private:
   C_OscExportCommunicationStackJ1939Part();

protected:
   typedef std::map<uint32_t,
                    std::map<uint32_t,
                             std::pair<uint32_t,
                                       C_OscCanSignal::E_J1939StringEncodingType> > >
      C_MapMsgIdxSigIdxToStringCounterAndDelimiter;
   typedef std::map<uint8_t,
                    std::list<C_OscExportCommStackJ1939MsgDataPart> >
      C_MapSourceAddressToMessageInfo;

   void m_InitSignalStringDelimiterMap(const std::vector<C_OscCanMessage> & orc_Messages,
                                       const C_OscNodeDataPool & orc_DataPool, const bool oq_IsTx,
                                       C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap);
   bool m_IsExportActive(void) const;
   static void mh_CreateSignalArraysForOneDirection(const bool oq_IsTx,
                                                    const C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap, stw::scl::C_SclStringList & orc_Data);
   static uint32_t mh_CountNumberElements(
      const C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap);
   static uint32_t mh_CountNumberElements(
      const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesPerTransportProtocol);
   static stw::scl::C_SclString mh_GetSignalDelimiterPartForOneDirection(const uint32_t ou32_MessageIndex,
                                                                         const uint32_t ou32_SignalIndex,
                                                                         const bool oq_IsTx,
                                                                         const C_MapMsgIdxSigIdxToStringCounterAndDelimiter & orc_SignalStringDelimiterMap);
   static stw::scl::C_SclString mh_GetSignalArrayElementNameForOneDirection(const bool oq_IsTx);
   static stw::scl::C_SclString mh_GetMessageArrayElementNameForOneDirection(const bool oq_IsTx,
                                                                             const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_Protocol);
   static stw::scl::C_SclString mh_GetMessageDefineElementNameForOneDirection(const bool oq_IsTx,
                                                                              const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_Protocol);
   void m_InitMessagesListPerTransportProtocolForAllProtocols(const std::vector<C_OscCanMessage> & orc_Messages,
                                                              C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesListPerTransportProtocolBam, C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesListPerTransportProtocolCmdt)
   const;
   void m_InitSourceAddressToMaxDlcMapsForAllProtocols(const std::vector<C_OscCanMessage> & orc_Messages,
                                                       std::map<uint8_t, uint16_t> & orc_SourceAddressToMaxDlcMapBam,
                                                       std::map<uint8_t, uint16_t> & orc_SourceAddressToMaxDlcMapCmdt)
   const;
   void m_InitMessagesListPerTransportProtocol(const std::vector<C_OscCanMessage> & orc_Messages,
                                               C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesListPerTransportProtocol, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol, uint32_t & oru32_NotNoneTpCounter)
   const;
   void m_InitSourceAddressToMaxDlcMap(const std::vector<C_OscCanMessage> & orc_Messages, std::map<uint8_t,
                                                                                                   uint16_t> & orc_SourceAddressToMaxDlcMap, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol)
   const;
   void m_InitMaxMessageSignalBitCount(const std::vector<C_OscCanMessage> & orc_Messages,
                                       const C_OscNodeDataPool & orc_DataPool, const bool oq_IsTx);
   static void mh_CreateMessageArrayEntriesForOneTransportProtocol(
      const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesTransportProtocolMap,
      stw::scl::C_SclString & orc_LastEntry,
      const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol,
      stw::scl::C_SclStringList & orc_Data, const bool oq_AppendLastEntry);
   void m_CreateTxMessageArrays(stw::scl::C_SclStringList & orc_Data) const;
   void m_CreateRxMessageArrays(stw::scl::C_SclStringList & orc_Data) const;
   static void mh_CreateRxMessageArrayForOneTransportProtocol(stw::scl::C_SclStringList & orc_Data,
                                                              const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol, const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesTransportProtocolMap);
   static stw::scl::C_SclString mh_GetMessageArrayPart(const uint32_t ou32_MessageIndex, const bool oq_IsTx,
                                                       const C_MapSourceAddressToMessageInfo & orc_MapSourceAddressToMessagesTransportProtocol, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol, bool & orq_Found);
   static void mh_CreateJ1939SpecificProtocolDefinitionSectionDefines(stw::scl::C_SclStringList & orc_Data,
                                                                      const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol, const std::map<uint8_t,
                                                                                                                                                                   uint16_t> & orc_TxMapSourceAddressToMaxDlc, const std::map<uint8_t,
                                                                                                                                                                                                                              uint16_t> & orc_RxMapSourceAddressToMaxDlc);
   static void mh_CreateJ1939SpecificProtocolDefinitionSectionDefineEntries(stw::scl::C_SclStringList & orc_Data,
                                                                            const std::map<uint8_t,
                                                                                           uint16_t> & orc_MapTransportProtocolSourceAddressToMaxDlc, const bool oq_IsTx, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol);
   static void mh_CreateDefineEntries(stw::scl::C_SclStringList & orc_Data, const std::map<uint8_t,
                                                                                           uint16_t> & orc_MapTransportProtocolSourceAddressToMaxDlc);
   static stw::scl::C_SclString mh_GetTxRxString(const bool oq_IsTx);
   static stw::scl::C_SclString mh_GetSectionEndString(const bool oq_IsTx, const std::map<uint8_t,
                                                                                          uint16_t> & orc_MapSourceAddressToMaxDlcCmdt, const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol);
   void m_CreateProtocolDefinitionArray(stw::scl::C_SclStringList & orc_Data) const;
   static void mh_HandleProtocolDefinitionArrayEntry(stw::scl::C_SclStringList & orc_Data,
                                                     const stw::scl::C_SclString & orc_DefineIfContent,
                                                     const stw::scl::C_SclString & orc_DefineIfNoContent,
                                                     const uint32_t ou32_Count, const bool oq_AppendComma);
   void m_AddInternalsDeclaration(stw::scl::C_SclStringList & orc_Data) const;
   static stw::scl::C_SclString mh_GetProtocolAsString(
      const C_OscCanUtilJ1939PgInfo::E_J1939TransportProtocol oe_TransportProtocol);

   const C_OscCanProtocol::E_Type me_Protocol;
   const uint16_t mu16_GenCodeVersion;
   const uint8_t mu8_InterfaceIndex;
   C_MapMsgIdxSigIdxToStringCounterAndDelimiter mc_TxSignalStringDelimiterMap;
   C_MapMsgIdxSigIdxToStringCounterAndDelimiter mc_RxSignalStringDelimiterMap;
   C_MapSourceAddressToMessageInfo mc_MapSourceAddressToTxMessagesTransportProtocolBam;
   C_MapSourceAddressToMessageInfo mc_MapSourceAddressToRxMessagesTransportProtocolBam;
   C_MapSourceAddressToMessageInfo mc_MapSourceAddressToTxMessagesTransportProtocolCmdt;
   C_MapSourceAddressToMessageInfo mc_MapSourceAddressToRxMessagesTransportProtocolCmdt;
   std::map<uint8_t, uint16_t> mc_TxMapSourceAddressToMaxDlcBam;
   std::map<uint8_t, uint16_t> mc_RxMapSourceAddressToMaxDlcBam;
   std::map<uint8_t, uint16_t> mc_TxMapSourceAddressToMaxDlcCmdt;
   std::map<uint8_t, uint16_t> mc_RxMapSourceAddressToMaxDlcCmdt;
   uint32_t mu32_MaxMessageSignalBitCount;
   static const stw::scl::C_SclString mhc_PROTOCOL_DEFINITION_VARIABLE_NAME;
};

/* -- Extern Global Variables --------------------------------------------------------------------------------------- */
}
} //end of namespace

#endif
