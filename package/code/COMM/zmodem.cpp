
#include "stdafx.h"
#include <io.h>
#ifndef _WIN32
#include <dos.h>
#endif
#include <fcntl.h>
#include <sys\stat.h>
#include <sys\utime.h>
#include <direct.h>
#include "zmodem.h"

#define ZMODEM_QUEUE_SIZE	2048
				  
void ZModem::Send(char *pSendFiles[], int nReturnCode, const char *pszReturnText)
{
    m_bIsTransmiting = TRUE;
	m_nAction = 1;
	//
//	m_pPort->EnableNotify(FALSE, FALSE);
	//
	m_pstrSendFile = pSendFiles;
    m_nTransferStatus = SS_InitSend;
	m_pfCurrentFile = NULL;
	m_nErrorCode = -1;
	m_bCancelOperation = FALSE;
	m_lDataTransmited = 0;
    m_nReturnCode = nReturnCode;
	m_strReturnText = pszReturnText;

	while (!m_lsSendData.IsEmpty())
	{
		CZModemDataBuffer *pBuf = (CZModemDataBuffer *)m_lsSendData.RemoveHead();
		delete pBuf;
	}

	m_lDataTotal = 0;
    m_nTransmitFileNum = 0;
    struct _stat fs;
    for (int i = 0; m_pstrSendFile[i] != NULL; i++)
    {
    	if (m_pstrSendFile[i][0] == '#')
    	{
			long lAddr;
			long lSize = 0;
			sscanf(m_pstrSendFile[i], "#%lx:%lx", &lAddr, &lSize);
    		m_lDataTotal += lSize;
    	}
    	else
    	{
    		if (_stat(m_pstrSendFile[i], &fs) == 0)
    		{
    			m_lDataTotal += fs.st_size;
    		}
    	}
    	m_nTransmitFileNum++;
    }
    while (m_nTransferStatus != SS_AllOver)
	{
		SendFile();
//		Sleep(10);
	}
    m_bIsTransmiting = FALSE;
    m_nTransferStatus = 0;
//	m_pPort->EnableNotify(TRUE, TRUE);
}

void ZModem::SendFile()
{	
	switch(m_nTransferStatus)
	{
		case  SS_InitSend:
			InitSend();
			m_nTransferStatus = SS_StartSend;
			m_nPacketDataLen = MAX_PACKET_DATA_LEN;
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
			break;

		case SS_StartSend:
		    BuildPacket(FALSE);
		    SendPacket();
			m_nFileIndex = -1;
			m_nTransferStatus = SS_NextFile;
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
			break;
			
		case SS_NextFile:
			++m_nFileIndex;
		    m_nErrorNumber = 0;
			m_nNoAckNumber = 0;
			if(m_pstrSendFile[m_nFileIndex] == NULL)
				m_nTransferStatus = SS_SendAllFileEnd;
			else
			{ 
				if (m_pstrSendFile[m_nFileIndex][0] == '#')
				{
					m_bMemFile = TRUE;
					long lAddr;
					sscanf(m_pstrSendFile[m_nFileIndex], "#%lx:%lx", &lAddr, &m_lMemData);
					m_pszMemData = (char *)lAddr;
					m_pfCurrentFile = NULL;
				}
				else
				{
					if (m_pstrSendFile[m_nFileIndex][0] == '\\' || m_pstrSendFile[m_nFileIndex][1] == ':')
					{
						m_strFileName = m_pstrSendFile[m_nFileIndex];
					}
					else
					{
						m_strFileName = m_strReceiveFilePath + m_pstrSendFile[m_nFileIndex];
					}
					m_bMemFile = FALSE;
					m_pszMemData = NULL;
					if ((m_pfCurrentFile = fopen(m_pstrSendFile[m_nFileIndex], "rb")) == NULL)
					{
						m_nTransferStatus = SS_AllEnd;
						m_nErrorCode = EC_ReadFileError;
						return;
					}
				}
				m_nTransferStatus = SS_SendFileName;
			}
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
			break;
		case SS_SendFileName:
		    BuildPacket(TRUE);
		    SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
		    //TRACE("File name sended.\n");
			m_nTransferStatus = SS_WaitFileNameAck;			
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
		    break;
		case SS_WaitFileNameAck:
		    if (m_nNoAckNumber >= m_nMaxNoAckNumber)
		    {
		 		m_nErrorCode = EC_NoAck;
		 		m_nTransferStatus = SS_AllEnd;   	
		    	break;
		    }
		    switch(GetReceiveData(TRUE))
		    {
		        case RD_ReceiveDataOK:
		        	m_nErrorNumber = 0;
		    		m_nNoAckNumber = 0;
		    		switch(CheckPacket())
				    {
				        case PT_SendFromStart:
		        		    m_lStartPos = 0;
		        		    m_nTransferStatus = SS_SendData;
							m_nErrorNumber = 0;
							m_nNoAckNumber = 0;
					        //TRACE("File name ack Received.\n");
				            break;
				        case PT_SendFromPos:
		    		        m_lStartPos = *(long *)&m_szReceiveBuf[1];
				            m_nTransferStatus = SS_SendData;   
							m_nErrorNumber = 0;
							m_nNoAckNumber = 0;
					        //TRACE("File name ack Received.\n");
		        		    break;
				        case PT_NextFile:
				            m_nTransferStatus = SS_NextFile;
					        //TRACE("File name ack Received.\n");
				            break;
				        case PT_AskCancelSend:
				        	m_nErrorCode = EC_PeerCancel;
				        	m_nTransferStatus = SS_AllEnd;
							//TRACE("exit send() due to recieving cancel packet\n");
			        		break;
			        	case PT_FileName:
							if (m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving file name packet\n");
							}
							else
							{
					            m_nNoAckNumber++;
						    	m_nTransferStatus = SS_SendFileName;
							}
							break;
			        	case PT_StartSend:
							if (m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving StartSend packet\n");
							}
							else
							{
					            m_nNoAckNumber++;
						    	m_nTransferStatus = SS_SendFileName;
							}
							break;
						default:
							//TRACE("exepected packet: %d\n", (int)CheckPacket());
			        		break;
			        }
			        break;		
		        case RD_CancelTransfer:
		            m_nTransferStatus = SS_CancelSend;
		            break;	
		        case RD_ReceiveError:
		        case RD_NoData:
		            m_nNoAckNumber++;
		        	m_nTransferStatus = SS_SendFileName;
					break;    
		    }
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
		    break;
		case SS_SendData:
		{
			//TRACE("Send data.\n");
			BOOL bWaitAck = TRUE;
			for (short i = 0; i < m_nWindowSize; i++)
			{
			    BOOL bLoop = TRUE;
			    CTime tmStart = CTime::GetCurrentTime();
				while (bLoop)
			    {
			    	if (m_pPort->IsDuplex())
					{
						switch(GetReceiveData(FALSE)) // no wait
				    	{    
				    	    case RD_ReceiveDataOK:
					    	    switch(CheckPacket())
					    	    {
						        	case PT_ACK:
							    		m_nErrorNumber = 0;
										m_nNoAckNumber = 0;
					        			bWaitAck = FALSE;
					        			break;
						        	case PT_NAK:
						        		m_lDataTransmited -= m_lStartPos;
							        	m_lStartPos = *(long *)&m_szReceiveBuf[1];
						        		m_lDataTransmited += m_lStartPos;
						    	    	i = 0;
						    			//m_pPort->FlushCommBuffer(TRUE, TRUE);
										break;
									case PT_NAK2:
					        			m_lDataTransmited -= m_lStartPos;
						        		m_lStartPos = *(long *)&m_szReceiveBuf[1];
						        		m_lDataTransmited += m_lStartPos;
							        	m_nErrorNumber++;
							        	if ((m_nErrorNumber == m_nMaxErrorNumber / 2) &&
							        		 m_nPacketDataLen > MIN_PACKET_DATA_LEN)
							        	{
							        		m_nPacketDataLen /= 2;
							        		//TRACE("change packet data len to %d\n", m_nPacketDataLen);		
								    	}
										if (m_nErrorNumber >= m_nMaxErrorNumber)
						        		{
						        			m_nErrorCode = EC_TooManyErrors;
							        		m_nTransferStatus = SS_AllEnd;
							        		return;
							        	}
						    	    	i = 0;
					        			//m_pPort->FlushCommBuffer(TRUE, TRUE);
						    			break;
							    	case PT_AskCancelSend:
								    	m_nErrorCode = EC_PeerCancel;
										m_nTransferStatus = SS_AllEnd;
										//TRACE("exit send() due to recieving cancel packet\n");
							        	return;
						        	case PT_FileName:
										if (1) //m_bServer)
										{
											m_nErrorCode = EC_PeerSend;
											m_nTransferStatus = SS_AllEnd;
											//TRACE("exit send() due to recieving file name packet\n");
										}
										return;
				        			case PT_StartSend:
										if (1) //m_bServer)
										{
											m_nErrorCode = EC_PeerSend;
											m_nTransferStatus = SS_AllEnd;
										}
										//TRACE("exit send() due to recieving StartSend packet\n");
										return;
								}
							    break;    	
					    	case RD_CancelTransfer:
					        	m_nTransferStatus = SS_CancelSend;
					        	return;
					    }
					}
					else
					{
						if (IsUserBreak())
						{
				        	m_nTransferStatus = SS_CancelSend;
				        	return;
						}
					}
//                    if (ZMODEM_QUEUE_SIZE /*m_pPort->GetOutQueueSize()*/ - m_pPort->GetCountOfBytesInOutQueue() >= MAX_PACKET_SIZE * 5 / 3 && m_pPort->CanSend())
                    if (m_pPort->CanSend())
				    {
				    	bLoop = FALSE;
				    }        
			    	CTimeSpan tmSpan = CTime::GetCurrentTime() - tmStart;
			    	if (tmSpan.GetTotalSeconds() > 15)
			    	{
//			    		m_pPort->FlushCommBuffer(FALSE, TRUE);
			    		bLoop = FALSE;
			    	}
			    }
			    
			    switch(SendFileData())
			    {
			        case SD_SendContinue:
		        	    break;
		        	case SD_SendEnd:
		        		m_nNoAckNumber = 0;
		            	m_nTransferStatus = SS_SendFileEnd;
			            return;
			    }    
			}   
			if (bWaitAck)
			{
				m_nNoAckNumber = 0;
   	        	m_nTransferStatus = SS_SendAskAck;
   	        }
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
   	    	break;
   	    }
		case SS_WaitSendDataAck:
		    switch(GetReceiveData(TRUE))
		    {
		        case RD_ReceiveDataOK:
					switch(CheckPacket())
					{
					    case PT_ACK:
					        m_nErrorNumber = 0;
					    	m_nNoAckNumber = 0;
					    	m_nTransferStatus = SS_SendData;
					    	break;
			    		case PT_NAK:
			        		m_lDataTransmited -= m_lStartPos;
			    			m_lStartPos = *(long *)&m_szReceiveBuf[1];
			        		m_lDataTransmited += m_lStartPos;
		        			//m_pPort->FlushCommBuffer(TRUE, TRUE);
					    	m_nTransferStatus = SS_SendData;
					    	break;
			    		case PT_NAK2:
					    	m_nErrorNumber++;
				        	if ((m_nErrorNumber == m_nMaxErrorNumber / 2) &&
				        		 m_nPacketDataLen > MIN_PACKET_DATA_LEN)
				        	{
				        		m_nPacketDataLen /= 2;		
				        		//TRACE("change packet data len to %d\n", m_nPacketDataLen);		
				        	}
					    	if (m_nErrorNumber >= m_nMaxErrorNumber)
					    	{
					    		m_nErrorCode = EC_TooManyErrors;
					    		m_nTransferStatus = SS_AllEnd;
					    		return;
					    	}
			        		m_lDataTransmited -= m_lStartPos;
			    			m_lStartPos = *(long *)&m_szReceiveBuf[1];
			        		m_lDataTransmited += m_lStartPos;
		        			//m_pPort->FlushCommBuffer(TRUE, TRUE);
					    	m_nTransferStatus = SS_SendData;
					    	break;
				        case PT_AskCancelSend:
				        	m_nErrorCode = EC_PeerCancel;
				        	m_nTransferStatus = SS_AllEnd;
							//TRACE("exit send() due to recieving cancel packet\n");
		        			break;
			        	case PT_FileName:
							if (1) //m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving file name packet\n");
							}
							break;
			        	case PT_StartSend:
							if (1) //m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving StartSend packet\n");
							}
							break;
		        	}
		        	break;		
		        case RD_ReceiveError:	
			    case RD_NoData:
			        m_nNoAckNumber++;
			        if (m_nNoAckNumber >= m_nMaxNoAckNumber)
			        {
			        	m_nErrorCode = EC_NoAck;
			        	m_nTransferStatus = SS_AllEnd;
			        	return;
			        }
			        m_nTransferStatus = SS_SendAskAck;
			        break;		
		        case RD_CancelTransfer:
		            m_nTransferStatus = SS_CancelSend;
		            break;	
			}
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
			break;    
		case SS_SendAskAck:  
			BuildPacket(TRUE);
			SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
		    m_nTransferStatus = SS_WaitSendDataAck;
		    break;
		case SS_SendFileEnd:   
		{
		    while (1)
		    {
		    	if (m_pPort->IsDuplex())
				{
					switch(GetReceiveData(FALSE)) // no wait
			    	{    
			    	    case RD_ReceiveDataOK:
				    	    switch(CheckPacket())
				    	    {
					        	case PT_NAK:
						    		m_lDataTransmited -= m_lStartPos;
							        m_lStartPos = *(long *)&m_szReceiveBuf[1];
					    			m_lDataTransmited += m_lStartPos;
									m_nTransferStatus = SS_SendData;
								    m_nNoAckNumber = 0;
			        				//m_pPort->FlushCommBuffer(TRUE, TRUE);
									return;
						        case PT_NAK2:
						        	m_lDataTransmited -= m_lStartPos;
							       	m_lStartPos = *(long *)&m_szReceiveBuf[1];
							    	m_lDataTransmited += m_lStartPos;
								   	m_nErrorNumber++;
						       		if ((m_nErrorNumber == m_nMaxErrorNumber / 2) &&
						       			 m_nPacketDataLen > MIN_PACKET_DATA_LEN)
							       	{
							       		m_nPacketDataLen /= 2;
							       		//TRACE("change packet data len to %d\n", m_nPacketDataLen);		
							       	}
							       	if (m_nErrorNumber >= m_nMaxErrorNumber)
							       	{
							       		m_nErrorCode = EC_TooManyErrors;
								   		m_nTransferStatus = SS_AllEnd;
						       			return;
							       	}
							        m_nTransferStatus = SS_SendData;
					        		//m_pPort->FlushCommBuffer(TRUE, TRUE);
					        		return;
							    case PT_AskCancelSend:
							       	m_nErrorCode = EC_PeerCancel;
							       	m_nTransferStatus = SS_AllEnd;
									//TRACE("exit send() due to recieving cancel packet\n");
						       		return;
						        case PT_FileName:
									if (1) //m_bServer)
									{
										m_nErrorCode = EC_PeerSend;
										m_nTransferStatus = SS_AllEnd;
										//TRACE("exit send() due to recieving file name packet\n");
									}
									return;
				        		case PT_StartSend:
									if (1) //m_bServer)
									{
										m_nErrorCode = EC_PeerSend;
										m_nTransferStatus = SS_AllEnd;
										//TRACE("exit send() due to recieving StartSend packet\n");
									}
									return;
							}
							break;    	
						case RD_CancelTransfer:
				       		m_nTransferStatus = SS_CancelSend;
					       	return;
				    }
				}
				else
				{
					if (IsUserBreak())
					{
			       		m_nTransferStatus = SS_CancelSend;
				       	return;
					}
				}
//			    if (m_pPort->GetOutQueueSize() - m_pPort->GetCountOfBytesInOutQueue() >= MAX_PACKET_SIZE * 5 / 3 && m_pPort->CanSend())
			    if (m_pPort->CanSend())
			    {
					break;
				}
			}        
			BuildPacket(TRUE);
			SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
//			m_nNoAckNumber = 0;
			m_nTransferStatus = SS_WaitFileEndAck;
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
			break;
		}
		case SS_WaitFileEndAck:
			if (m_nNoAckNumber >= m_nMaxNoAckNumber)
			{
				m_nErrorCode = EC_NoAck;
				m_nTransferStatus = SS_AllEnd;
				return;
			}
		    switch(GetReceiveData(TRUE))
		    {
		        case RD_ReceiveDataOK:
				    switch(CheckPacket())
					{
				        case PT_FileAck:
							if (!m_bMemFile && m_pfCurrentFile != NULL)
							{
								fclose(m_pfCurrentFile);
								m_pfCurrentFile = NULL;
							}
				            m_nTransferStatus = SS_NextFile;
			    	        break;  
			        	case PT_NAK:
			        		m_lDataTransmited -= m_lStartPos;
				            m_lStartPos = *(long *)&m_szReceiveBuf[1];
			        		m_lDataTransmited += m_lStartPos;
				            m_nTransferStatus = SS_SendData;
				            m_nNoAckNumber = 0;
		        			//m_pPort->FlushCommBuffer(TRUE, TRUE);
				            break;
				        case PT_AskCancelSend:
				        	m_nErrorCode = EC_PeerCancel;
			    	    	m_nTransferStatus = SS_AllEnd;
							//TRACE("exit send() due to recieving cancel packet\n");
			        		break;
			        	case PT_FileName:
							if (1) //m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving file name packet\n");
							}
							break;
			        	case PT_StartSend:
							if (1) //m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving StartSend packet\n");
							}
							break;
				    }    
					TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
					break;
				case RD_ReceiveError:    
		        case RD_NoData:
		            m_nNoAckNumber ++;
		            if (m_nNoAckNumber >= m_nMaxNoAckNumber)
		            {
		            	m_nErrorCode = EC_NoAck;
		            	m_nTransferStatus = SS_AllEnd;
		            	return;
		            }
		            m_nTransferStatus = SS_SendFileEnd;            
		            break;
		        case RD_CancelTransfer:
		            m_nTransferStatus = SS_CancelSend;
		            break;	
		    }
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
		    break;	
		case SS_SendAllFileEnd:
		{
			BuildPacket(FALSE);
			SendPacket();
		    m_nNoAckNumber = 0;
		    m_nErrorCode = 0;
		    m_nTransferStatus = SS_AllEnd;
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
		    break;    
		}
		case SS_WaitAllFileEndAck:    
			if (m_nNoAckNumber >= m_nMaxNoAckNumber)
			{
				m_nErrorCode = EC_NoAck;
				m_nTransferStatus = SS_AllEnd;
				return;
			}
		    switch(GetReceiveData(TRUE))
		    {
		        case RD_ReceiveDataOK:
				    switch(CheckPacket())
					{
					    case PT_AllFileAck:
							if (!m_bMemFile && m_pfCurrentFile != NULL)
							{
								fclose(m_pfCurrentFile);
								m_pfCurrentFile = NULL;
							}
					        m_nErrorCode = 0;
					        m_nTransferStatus = SS_AllEnd;
					        break;
				        case PT_AskCancelSend:
				        	m_nErrorCode = EC_PeerCancel;
				        	m_nTransferStatus = SS_AllEnd;
							//TRACE("exit send() due to recieving cancel packet\n");
			        		break;
			        	case PT_FileName:
							if (1) //m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving file name packet\n");
							}
							break;
			        	case PT_StartSend:
							if (1) //m_bServer)
							{
								m_nErrorCode = EC_PeerSend;
								m_nTransferStatus = SS_AllEnd;
								//TRACE("exit send() due to recieving StartSend packet\n");
							}
							break;
		            }
		            break;
		        case RD_ReceiveError:
		        case RD_NoData:
		            m_nNoAckNumber++; 
		            m_nTransferStatus = SS_SendAllFileEnd;    
		            break;
		        case RD_CancelTransfer:
		            m_nErrorCode = 0;
		            m_nTransferStatus = SS_AllEnd;
		            break;	
		    }
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
		    break;        
		case SS_CancelSend:
		    BuildPacket(FALSE);
		    SendPacket();
/*
		    if (m_pPort->GetLineStatus() != CModem::LS_Connected)
		    {
		    	m_nErrorCode = EC_LineDisconnected;
		    }
		    else
		    {
		    	m_nErrorCode = EC_UserBreak;
		    }
*/
	    	m_nErrorCode = EC_UserBreak;
		    m_nTransferStatus = SS_AllEnd;
		    m_pPort->FlushCommBuffer(TRUE, FALSE);
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), m_nTransferStatus);
		    break; 
		case SS_AllEnd:
			if (!m_bMemFile && m_pfCurrentFile)
			{
				fclose(m_pfCurrentFile);
				m_pfCurrentFile = NULL;
			}
		    //while (GetReceiveData(FALSE) != RD_NoData);
		    m_nTransferStatus = SS_AllOver;
		    //TRACE("finish transfer, error code = %d\n", m_nErrorCode);
			TRACE(TEXT("Tick = %08d. Operate ID = %03d.\n"), GetTickCount(), m_nTransferStatus);
			break;    
		default:
			//TRACE("Invalid value of m_nTransferStatus in SendFile.\n");
			break;
	}	
}

void ZModem::Receive(CStringArray *pReceiveFiles, BOOL bWait)
{
    m_bIsTransmiting = TRUE;
	m_nAction = 2;
	//
//	m_pPort->EnableNotify(FALSE, FALSE);
    //
	m_nTransferStatus = RS_InitReceive;
    m_nErrorCode = -1;
	m_bCancelOperation = FALSE;
	m_lDataTransmited = 0;
    m_pfCurrentFile = NULL;
    m_pReceiveFiles = pReceiveFiles;
    m_bReceiveWait = bWait;

	while (!m_lsReceiveData.IsEmpty())
	{
		CZModemDataBuffer *pBuf = (CZModemDataBuffer *)m_lsReceiveData.RemoveHead();
		delete pBuf;
	}

    while (m_nTransferStatus != RS_AllOver)
	{
		ReceiveFile();
//		Sleep(5);
	}
    m_bIsTransmiting = FALSE;
    m_nTransferStatus = 0;
//	m_pPort->EnableNotify(TRUE, TRUE);
}

void ZModem::ReceiveFile()
{
    switch (m_nTransferStatus)
    {
    	case RS_InitReceive:
    		m_nErrorNumber = 0;
    		m_nNoAckNumber = 0;
    		m_nTransferStatus = RS_ReceiveFileName;
			m_nPacketDataLen = MAX_PACKET_DATA_LEN;
        	m_nFileIndex = -1;
			m_nTransmitFileNum = -1;
			m_pszMemData = NULL;
			m_lMemData = 0;
			m_lMemAlloc = 0;
			break;
    	case RS_ReceiveFileName:    
        	if (m_nErrorNumber >= m_nMaxErrorNumber)
        	{
        		m_nErrorCode = EC_TooManyErrors;
        		m_nTransferStatus = RS_AllEnd;
        		return;
        	}
		    if (m_nNoAckNumber >= m_nMaxNoAckNumber)
		    {
		 		m_nErrorCode = EC_NoAck;
		 		m_nTransferStatus = RS_AllEnd;   	
		    	break;
		    }
        	switch(GetReceiveData(TRUE))
        	{     
	            case RD_ReceiveDataOK:
    	            switch(CheckPacket())
        	        {
            	        case PT_AllFileEnd:
                	        m_nReturnCode = (int)m_szReceiveBuf[1];
                	        m_strReturnText = &m_szReceiveBuf[2];
                	        m_nTransferStatus = RS_AllEnd;
                	        m_nErrorCode = 0;
                	        //m_nTransferStatus = RS_AllEnd;//RS_SendAllFileEndAck;
                    	    break;
                    	case PT_FileEnd:
                    		{
	                    		if (m_nFileIndex >= 0)
	                    		{
	                    			long lPos = *(long *)&m_szReceiveBuf[1];
	                    			if (m_lStartPos == lPos)
	                    			{
	                    				m_nTransferStatus = RS_SendFileEndAck;
	                    			}
	                    			else
	                    			{
	                    				m_nTransferStatus = RS_SendNak;
	                    			}
	                    		}
	                    	}
    	                	break;
        	            case PT_FileName:
            	            m_nErrorNumber = 0;
                	        m_nNoAckNumber = 0;
							if (m_nTransmitFileNum >= 0 && m_nTransmitFileNum == m_nFileIndex + 1)
							{
					       		m_nTransferStatus = RS_AllEnd;
							}
							else
							{
								m_nTransferStatus = RS_TreateFileName;
				    			m_nFileIndex++;
							}
							break;
						case PT_StartSend:
            	            m_nErrorNumber = 0;
                	        m_nNoAckNumber = 0;
							if (m_nTransmitFileNum >= 0 && m_nTransmitFileNum == m_nFileIndex + 1)
							{
					       		m_nTransferStatus = RS_AllEnd;
							}
							break;
						case PT_AskCancelSend:
				        	m_nErrorCode = EC_PeerCancel;
				       		m_nTransferStatus = RS_AllEnd;
			       			break;

						case 0: //PT_SendRing:
            	            m_nErrorNumber = 0;
                	        m_nNoAckNumber = 0;
							//m_bHasRing = TRUE;
				        	m_nErrorCode = EC_NoPacket;
				       		m_nTransferStatus = RS_AllEnd;
							break;

				    	default:
/*				    		
				    		if (!m_bReceiveWait && m_nFileIndex < 0)
				    		{
					        	m_nErrorCode = EC_NoPacket;
					       		m_nTransferStatus = RS_AllEnd;
				    		}
*/
				        	break;    
                	}
                	break;
            	case RD_ReceiveError:
            		m_nErrorNumber++;
                	break;
            	case RD_NoData:
                	m_nNoAckNumber++;	         
		    		if (!m_bReceiveWait && m_nFileIndex < 0)
		    		{
			        	m_nErrorCode = EC_NoPacket;
			       		m_nTransferStatus = RS_AllEnd;
		    		}
                	else if (m_nTransmitFileNum >= 0 && m_nTransmitFileNum == m_nFileIndex + 1)
                	{
			        	m_nErrorCode = 0;
			       		m_nTransferStatus = RS_AllEnd;
                	}
                	break;
        		case RD_CancelTransfer:
        			m_nTransferStatus = RS_CancelReceive;
        			break;
        	}
        	break;
		case RS_TreateFileName:   
			switch(TreateReceiveFileName())
			{
				case TFN_NewFile:
					m_nTransferStatus = RS_AskNewFile;
					break;
				case TFN_OldFile:
					m_nTransferStatus = RS_AskOldFile;
					break;
				case TFN_ExistFile:
					m_nTransferStatus = RS_AskNextFile;
					break;
				case TFN_FileError:
					m_nErrorCode = EC_ReadFileError;
					m_nTransferStatus = RS_AllEnd;    
					break;
        	}
        	break;
    	case RS_AskNewFile:
    	case RS_AskOldFile:
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
//        	m_nErrorNumber = 0;
 //       	m_nNoAckNumber = 0;
        	m_nTransferStatus = RS_WaitNameReceiveData;
			//TRACE("begin transfer file : %s.\n", (const char *)m_strFileName);
    		break;
    	case RS_AskNextFile:
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
//        	m_nErrorNumber = 0;
//			m_nNoAckNumber = 0;
			if (m_pReceiveFiles)
			{
				m_pReceiveFiles->Add(m_strFileName);
			}
        	m_nTransferStatus = RS_ReceiveFileName;
        	break;	    
    	case RS_WaitNameReceiveData:
    		if (m_nErrorNumber >= m_nMaxErrorNumber)
    		{
    			m_nErrorCode = EC_TooManyErrors;
    			m_nTransferStatus = RS_AllEnd;
    			return;
    		}
		    if (m_nNoAckNumber >= m_nMaxNoAckNumber)
		    {
		 		m_nErrorCode = EC_NoAck;
		 		m_nTransferStatus = RS_AllEnd;   	
		    	break;
		    }
        	switch(GetReceiveData(TRUE))
        	{     
    	        case RD_ReceiveDataOK:
	                switch(CheckPacket())
        	        {
            	        case PT_FileName:
                			if (m_nFileAttrib == TFN_NewFile)
							{
								m_nTransferStatus = RS_AskNewFile;
							}
							else
							{
								m_nTransferStatus = RS_AskOldFile;
							}
                    		break;
                    	case PT_DataPacket:
                       		m_nWindowNumber = m_nWindowSize / 2;
                       		m_nTransferStatus = RS_TreateReceiveData;
				        	m_nErrorNumber = 0;
							m_nNoAckNumber = 0;
                       		break;   
			        	case PT_AskCancelSend:
				        	m_nErrorCode = EC_PeerCancel;
				       		m_nTransferStatus = RS_AllEnd;
			       			break;
                    	case PT_FileEnd:
                    	{
	                   		long lPos = *(long *)&m_szReceiveBuf[1];
	                   		if (m_lStartPos == lPos)
	                   		{
	                   			m_nTransferStatus = RS_SendFileEndAck;
	                   		}
	                   		else
	                   		{
				            	//TRACE("Receive packet, start pos = %ld\n", *(long *)&m_szReceiveBuf[1]);
	                   			m_nTransferStatus = RS_SendNak;
	                   		}
                     		break;
                   		}
                    	case PT_AskAck:
                    		//TRACE("Receive ask ack packet.\n");	
					   		m_nWindowNumber = m_nWindowSize / 2;                    	                    	
                       		m_nTransferStatus = RS_SendNak;
                       		break;
                	}
                	break;
            	case RD_ReceiveError:
                	m_nErrorNumber++;	         
            		break;
            	case RD_NoData:
                	m_nNoAckNumber++;	         
                	break;
        		case RD_CancelTransfer:
        			m_nTransferStatus = RS_CancelReceive;
        			break;
        	}
        	break;              
    	case RS_TreateReceiveData:
//           	TRACE("ok: Receive packet, start pos = %ld, %ld\n", *(long *)&m_szReceiveBuf[1], m_lStartPos);
			if (m_lStartPos < *(long *)&m_szReceiveBuf[1]) // check offset       
        	{
            	//
            	//TRACE("Receive packet, start pos = %ld\n", *(long *)&m_szReceiveBuf[1]);
            	if (m_pPort->IsDuplex())
				{
					m_nTransferStatus = RS_SendNak;
				}
				else
				{
		        	m_nTransferStatus = RS_WaitDataReceive;
				}
            	break;
        	}
        	else if (m_lStartPos > *(long *)&m_szReceiveBuf[1])
        	{
        		// repeat data, ignore
    			m_nWindowNumber = m_nWindowSize / 2;
        		m_nTransferStatus = RS_WaitDataReceive;
        		break;    
        	}
        	// now m_lStartPos == *(long *)&m_szReceiveBuf[1]
        	// save data to file
        	m_lStartPos += SaveDataToFile(&m_szReceiveBuf[5], m_nReceiveDataSize - 5);
        	m_nWindowNumber++;
        	if (m_nWindowNumber >= m_nWindowSize && m_pPort->IsDuplex())
        	{
            	m_nWindowNumber = 0;
            	m_nErrorNumber = 0;
            	m_nTransferStatus = RS_SendAck;
            	break;
        	}
        	m_nTransferStatus = RS_WaitDataReceive;
        	break;    
    	case RS_WaitDataReceive:
    	{
        	if (m_nErrorNumber >= m_nMaxErrorNumber)
        	{
        		m_nErrorCode = EC_TooManyErrors;
        		m_nTransferStatus = RS_AllEnd;
        		return;
        	}
		    if (m_nNoAckNumber >= m_nMaxNoAckNumber)
		    {
		 		m_nErrorCode = EC_NoAck;
		 		m_nTransferStatus = RS_AllEnd;   	
		    	break;
		    }
        	int nRet = GetReceiveData(TRUE);
        	switch(nRet)
        	{     
            	case RD_ReceiveDataOK:
                	switch(CheckPacket())
                	{
                    	case PT_FileEnd:
                    	{
	                   		long lPos = *(long *)&m_szReceiveBuf[1];
	                   		if (m_lStartPos == lPos)
	                   		{
	                   			m_nTransferStatus = RS_SendFileEndAck;
	                   		}
	                   		else
	                   		{
				            	//TRACE("Receive packet, start pos = %ld\n", *(long *)&m_szReceiveBuf[1]);
	                   			m_nTransferStatus = RS_SendNak;
	                   		}
                     		break;
                   		}
                    	case PT_AskAck:
                    		//TRACE("Receive ask ack packet.\n");	
					   		m_nWindowNumber = m_nWindowSize / 2;                    	                    	
                       		m_nTransferStatus = RS_SendNak;
                       		break;
                    	case PT_DataPacket:
                       		m_nTransferStatus = RS_TreateReceiveData;
                       		break;   
		        		case PT_AskCancelSend:
				        	m_nErrorCode = EC_PeerCancel;
			        		m_nTransferStatus = RS_AllEnd;
		        			break;
                	}
                	break;
            	case RD_ReceiveError:
                	//TRACE("Receive data error = %d, m_lStartPos = %ld, window = %d.\n",
                	//	nRet, m_lStartPos, m_nWindowNumber);
                	m_nErrorNumber++;	         
                	if (m_pPort->IsDuplex())
					{
						m_nTransferStatus = RS_SendNak2;	
                	}
					break;
            	case RD_NoData:
                	m_nNoAckNumber++;	         
                	break;
        		case RD_CancelTransfer:
        			m_nTransferStatus = RS_CancelReceive;
        			break;
        	}
        	break;
        }
    	case RS_SendAck:
    		//TRACE("send ack.\n");
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
        	m_nTransferStatus = RS_WaitDataReceive;
        	break;
    	case RS_SendNak:
    		//TRACE("send nak.\n");
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
    		m_nWindowNumber = m_nWindowSize / 2;
        	m_nTransferStatus = RS_WaitDataReceive;
    		break;            
    	case RS_SendNak2:
    		//TRACE("send nak2.\n");
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
    		m_nWindowNumber = m_nWindowSize / 2;
        	m_nTransferStatus = RS_WaitDataReceive;
    		break;            
    	case RS_SendFileEndAck:
			if (!m_bMemFile && m_pfCurrentFile != NULL)
			{
				fclose(m_pfCurrentFile);
				m_pfCurrentFile = NULL;
				//TRACE("end transfer file : %s", (const char *)m_strFileName);
#ifdef _WIN32
				int hFile;
				if ((hFile = _open(m_strFileName, _O_RDWR)) >= 0)
				{
					struct tm time;
					memset(&time, 0, sizeof(time));
					time.tm_sec = m_tmFile.GetSecond();
					time.tm_min = m_tmFile.GetMinute();
					time.tm_hour = m_tmFile.GetHour();
					time.tm_mday = m_tmFile.GetDay();
					time.tm_mon = m_tmFile.GetMonth() - 1;
					time.tm_year = m_tmFile.GetYear() - 1900;
					struct _utimbuf ftime;
					ftime.actime = mktime(&time);
					ftime.modtime = ftime.actime;
					_futime(hFile, &ftime);
					_close(hFile);
				}
#else
				int hFile;
				if (_dos_open(m_strFileName, _O_RDONLY, &hFile) == 0)
				{
					unsigned nDate = 0;
					unsigned nTime = 0;
					nTime |= m_tmFile.GetSecond() / 2;
					nTime |= m_tmFile.GetMinute() << 5;
					nTime |= m_tmFile.GetHour() << 11;
					nDate |= m_tmFile.GetDay();
					nDate |= m_tmFile.GetMonth() << 5;
					nDate |= (m_tmFile.GetYear() - 1980) << 9;
					_dos_setftime(hFile, nDate, nTime);
					_dos_close(hFile);
				}
#endif			
				if (m_pReceiveFiles)
				{
					m_pReceiveFiles->Add(m_strFileName);
				}
			}
			else if (m_bMemFile && m_pszMemData != NULL)
			{
				if (m_pReceiveFiles)
				{
					m_strFileName = MakeMemFileName(m_pszMemData, m_lMemData, m_lMemAlloc, m_lSessionID);
					m_pReceiveFiles->Add(m_strFileName);
				}
				else
				{
					delete [] m_pszMemData;
				}
				m_pszMemData = NULL;
				m_lMemData = 0;
				m_lMemAlloc = 0;
			}
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
        	m_nErrorNumber = 0;
        	m_nNoAckNumber = 0;
        	m_nTransferStatus = RS_ReceiveFileName;
        	break;	
    	case RS_SendAllFileEndAck:
		{
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
			for (int i = 0; i < 2; i++)
			{
				int nRet = GetReceiveData(TRUE);
				if (nRet == RD_ReceiveDataOK || nRet == RD_ReceiveError)
        		{     
	        		m_nTransferStatus = RS_SendAllFileEndAck;
               		break;
				}
				else
				{
		       		m_nErrorCode = 0;
					m_nTransferStatus = RS_AllEnd;
				}
			}
			break;
		}
    	case RS_AllEnd:
			if (!m_bMemFile && m_pfCurrentFile != NULL)
			{
				fclose(m_pfCurrentFile);
				m_pfCurrentFile = NULL;
				//TRACE("end transfer file : %s", (const char *)m_strFileName);
#ifdef _WIN32
				int hFile;
				if ((hFile = _open(m_strFileName, _O_RDWR)) >= 0)
				{
					struct tm time;
					memset(&time, 0, sizeof(time));
					time.tm_sec = m_tmFile.GetSecond();
					time.tm_min = m_tmFile.GetMinute();
					time.tm_hour = m_tmFile.GetHour();
					time.tm_mday = m_tmFile.GetDay();
					time.tm_mon = m_tmFile.GetMonth() - 1;
					time.tm_year = m_tmFile.GetYear() - 1900;
					struct _utimbuf ftime;
					ftime.actime = mktime(&time);
					ftime.modtime = ftime.actime;
					_futime(hFile, &ftime);
					_close(hFile);
				}
#else
				int hFile;
				if (_dos_open(m_strFileName, _O_RDONLY, &hFile) == 0)
				{
					unsigned nDate = 0;
					unsigned nTime = 0;
					nTime |= m_tmFile.GetSecond() / 2;
					nTime |= m_tmFile.GetMinute() << 5;
					nTime |= m_tmFile.GetHour() << 11;
					nDate |= m_tmFile.GetDay();
					nDate |= m_tmFile.GetMonth() << 5;
					nDate |= (m_tmFile.GetYear() - 1980) << 9;
					_dos_setftime(hFile, nDate, nTime);
					_dos_close(hFile);
				}
	#endif			
			}
			else if (m_bMemFile && m_pszMemData != NULL)
			{
				delete [] m_pszMemData;
				m_pszMemData = NULL;
			}
		    //while (GetReceiveData(FALSE) != RD_NoData);
        	m_nTransferStatus = RS_AllOver;
        	break;
    	case RS_CancelReceive:
        	BuildPacket(TRUE);
        	SendPacket();
			SwitchToReceive();
			m_bHasRing = FALSE;
/*
		    if (m_pPort->GetLineStatus() != CModem::LS_Connected)
		    {
		    	m_nErrorCode = EC_LineDisconnected;
		    }
		    else
		    {
        		m_nErrorCode = EC_UserBreak;
        	}
  */
       		m_nErrorCode = EC_UserBreak;
        	m_nTransferStatus = RS_AllEnd;
            m_pPort->FlushCommBuffer(TRUE, FALSE);
			break;            
		default:
			//TRACE("Invalid value of m_nTransferStatus in ReceiveFile.\n");
			break;
	}
}

int ZModem::GetReceiveData(BOOL bWait)
{
	if (m_lsReceiveData.IsEmpty())
	{
		return GetReceiveData2(bWait);
	}
	else
	{
		CZModemDataBuffer *pBuf = (CZModemDataBuffer *)m_lsReceiveData.RemoveHead();
		memcpy(m_szReceiveBuf, pBuf->m_pszBuffer, pBuf->m_cbBuffer);
		m_nReceiveDataSize = pBuf->m_cbBuffer;
		delete pBuf;
	}
	return RD_ReceiveDataOK;
}

int ZModem::GetReceiveData2(BOOL bWait)
{
	
	if (IsUserBreak(TRUE))
	{
		return RD_CancelTransfer;
	}
	
	if (!bWait && m_pPort->GetCountOfBytesInInQueue(11) <= 10)
	{
		return RD_NoData;
	}

	DWORD dwStartTime = GetTickCount();
	
	int nPacketFlags = 0;
	while (nPacketFlags < PACKET_FLAG_NUM)
	{
		if (!bWait && m_pPort->IsInQueueEmpty())
		{
			char szBuf[PACKET_FLAG_NUM + 1];
			for (int i = 0; i < nPacketFlags; i++)
			{
				szBuf[i] = PACKET_FLAG;
			}
			if (nPacketFlags > 0)
			{
				m_pPort->UnReceive(szBuf, nPacketFlags);
			}
			return RD_NoData;
		}
		char ch;
		while (nPacketFlags < PACKET_FLAG_NUM && m_pPort->Receive(&ch, 1) == 1)
		{
			if (ch == PACKET_FLAG)
			{
				nPacketFlags++;
			}
			else
			{
				//TRACE("char = %x", (int)ch);
				nPacketFlags = 0;
			}
		}
		if (nPacketFlags == PACKET_FLAG_NUM)
		{
			break;
		}
		if (abs((int)(GetTickCount() - dwStartTime)) >= m_nMaxWaitPacketTime)
		{
			char szBuf[PACKET_FLAG_NUM + 1];
			for (int i = 0; i < nPacketFlags; i++)
			{
				szBuf[i] = PACKET_FLAG;
			}
			if (nPacketFlags > 0)
			{
				m_pPort->UnReceive(szBuf, nPacketFlags);
			}
			return RD_NoData;
		}
		if (IsUserBreak())
		{
			return RD_CancelTransfer;
		}
	}
	dwStartTime = GetTickCount();
	char szBuf[8];
	int nCount = 0;
	while (nCount < 6)
	{
		nCount += m_pPort->Receive(&szBuf[nCount], 6 - nCount);
		if (nCount >= 6)
		{
			break;
		}
		if (!bWait)
		{
			char szBuf2[PACKET_FLAG_NUM + 1];
			for (int i = 0; i < PACKET_FLAG_NUM; i++)
			{
				szBuf2[i] = PACKET_FLAG;
			}
			m_pPort->UnReceive(szBuf2, PACKET_FLAG_NUM);
			m_pPort->UnReceive(szBuf, nCount);
			return RD_NoData;	 
		} 
		if (abs((int)(GetTickCount() - dwStartTime)) >= m_nMaxWaitPacketTime * 2)
		{
			return RD_NoData;
		}
		if (IsUserBreak())
		{
			return RD_CancelTransfer;
		}
	}
	unsigned short nLen;
	nLen = *(unsigned short *)szBuf;
	if ((unsigned short)(~nLen) != *((unsigned short *)&szBuf[2]))
	{
//		TRACE("receive data len error, len = %x\n", nLen);
		return RD_ReceiveError;
	}
	unsigned short nCRC = *(unsigned short *)&szBuf[4];
	dwStartTime = GetTickCount();
	nCount = 0;
	int nLeft = nLen;
	while (nLeft > 0)
	{
		while (nLeft > 0)
		{
			int nRead = m_pPort->Receive(&m_szReceiveBuf[nCount], nLeft);
			if (nRead <= 0)
			{
				break;
			}
			nCount += nRead;
			nLeft -= nRead;		
		}
		if (nLeft == 0)
		{
			break;
		}
		if (abs((int)(GetTickCount() - dwStartTime)) >= m_nMaxWaitPacketTime * 2)
		{
			return RD_NoData;
		}
		if (IsUserBreak())
		{
			return RD_CancelTransfer;
		}
	}
	if (CRC(m_szReceiveBuf, nLen) != nCRC)
	{
		BOOL bOverRun = FALSE;
		int nFlag = 0;
		for (unsigned short i = 0; i < nLen; i++)
		{
			if (m_szReceiveBuf[i] == PACKET_FLAG)
			{
				nFlag++;
				if (nFlag == PACKET_FLAG_NUM)
				{
					bOverRun = TRUE;
					break;
				}
			}
			else
			{
				nFlag = 0;
			}	
		}
		if (bOverRun)
		{
#if 0
			FILE *fp = fopen("zlog.txt", "a");
			if (fp)
			{
				fprintf(fp, "Receive data over run, len = %d, offset = %d\n", nLen, i);
				fclose(fp);
			}
#endif
//			TRACE("Receive data over run, len = %d, offset = %d\n", nLen, i);
			return RD_OverRun;
		}
		else
		{
//			TRACE("Receive data crc error, len = %d\n", nLen);
#if 0
			FILE *fp = fopen("zlog.txt", "a");
			if (fp)
			{
				fprintf(fp, "Receive data crc error, len = %d\n", nLen);
				fclose(fp);
			}
#endif
			return RD_ReceiveError;
		}
	}
	//
	nCount = 0;
	for (unsigned short i = 0; i < nLen; i++)
	{
		if (m_szReceiveBuf[i] == PACKET_FLAG)
		{
			nCount++;
		}
		else
		{
			nCount = 0;
		}
		if (nCount == 3)
		{
			nCount = 0;
			memcpy(&m_szReceiveBuf[i + 1], &m_szReceiveBuf[i + 2], nLen - i - 1);
			nLen--;
		}
	}
	m_nReceiveDataSize = nLen;
	
	if (m_szReceiveBuf[0] & 0x80)
	{
		m_pPort->SetIoDirection(0);
		m_bHasRing = TRUE;
		if (m_szReceiveBuf[0] & 0x40)
		{
			m_bPeerHasDataToSend = TRUE;
		}
		else
		{
			m_bPeerHasDataToSend = FALSE;
		}
				
/*
		if (!m_lsSendData.IsEmpty())
		{
			WritePendingData();
		}
*/
	}
	else if (m_bHasRing)
	{
		m_bHasRing = FALSE;
	}
	m_dwLastReceiveTime = GetTickCount();
	m_bEverReceived = TRUE;

	return RD_ReceiveDataOK;
}
	
unsigned short ZModem::CRC(char *s,int len)
{
    unsigned short acc=0,i;
    while(len--)
    {
		acc=acc^(*s++<<8);
		for(i=0;i++<8;)
		{
			if(acc&0x8000)
				acc=((acc<<1)^0x1021);
			else
				acc<<=1;
		}
    }
   	unsigned short nTmp;
	nTmp = (unsigned short)acc;
	acc = acc << 8;
	nTmp = nTmp >> 8;
	nTmp &= 0x00ff;
	acc |= (unsigned short)nTmp;
	return acc;
}


int ZModem::CheckPacket()
{
	return m_szReceiveBuf[0] & 0x3f;
}
 
void ZModem::BuildPacket(BOOL bPassRing, BOOL bHasDataToSend)
{
	for (int i = 0; i < PACKET_FLAG_NUM; i++)
	{
		m_szSendBuf[i] = PACKET_FLAG;
	}
	int nSub = PACKET_FLAG_NUM + 6;
	int nStartSub = nSub;
	
	switch (m_nTransferStatus)
	{
		case SS_SendFileName:
		{
			m_szSendBuf[nSub] = PT_FileName;
			nSub++;
			CString strFileName;
			if (m_pstrSendFile[m_nFileIndex][0] == '\\' || m_pstrSendFile[m_nFileIndex][1] == ':')
			{
				const char *psz = m_pstrSendFile[m_nFileIndex];
				int i = strlen(m_pstrSendFile[m_nFileIndex]) - 1;
				for (; i >= 0 && psz[i] != '\\'; i--);
				i++;
				strFileName = &psz[i];				
			}
			else
			{
				strFileName = m_pstrSendFile[m_nFileIndex];
			}
			strcpy(&m_szSendBuf[nSub], strFileName);
			nSub += strFileName.GetLength() + 1;
			char szBuf[30];
			if (m_bMemFile)
			{
				CTime tm = CTime::GetCurrentTime();
				sprintf(szBuf, "%d/%02d/%02d %02d:%02d:%02d", tm.GetYear(), tm.GetMonth(), tm.GetDay(), 
					tm.GetHour(), tm.GetMinute(), tm.GetSecond());
				strcpy(&m_szSendBuf[nSub], szBuf);
				nSub += strlen(szBuf) + 1;
				sprintf(szBuf, "%lx", (long)m_lMemData);
				strcpy(&m_szSendBuf[nSub], szBuf);
				nSub += strlen(szBuf) + 1;
			}
			else
			{
				struct _stat Stat;
				_stat(m_pstrSendFile[m_nFileIndex], &Stat);
				CTime tm(Stat.st_mtime);
				sprintf(szBuf, "%d/%02d/%02d %02d:%02d:%02d", tm.GetYear(), tm.GetMonth(), tm.GetDay(), 
					tm.GetHour(), tm.GetMinute(), tm.GetSecond());
				strcpy(&m_szSendBuf[nSub], szBuf);
				nSub += strlen(szBuf) + 1;
				sprintf(szBuf, "%lx", (long)Stat.st_size);
				strcpy(&m_szSendBuf[nSub], szBuf);
				nSub += strlen(szBuf) + 1;
			}
			sprintf(szBuf, "%lx", (long)m_lDataTotal);
			strcpy(&m_szSendBuf[nSub], szBuf);
			nSub += strlen(szBuf) + 1;
			sprintf(szBuf, "%x", m_nTransmitFileNum);
			strcpy(&m_szSendBuf[nSub], szBuf);
			nSub += strlen(szBuf) + 1;
			break;
		}
		case SS_SendData:
		{
			m_szSendBuf[nSub] = PT_DataPacket;
			nSub++;
		    long *pPos = (long *)&m_szSendBuf[nSub];
		    *pPos = m_lStartPos;
		    nSub += sizeof(long);
		    int nRead;
		    if (m_bMemFile)
		    {
		    	nRead = m_nPacketDataLen;
		    	if (m_lMemData - m_lStartPos < nRead)
		    	{
		    		nRead = (int)(m_lMemData - m_lStartPos);
		    	}
		    	if (nRead > 0)
		    	{
		    		memcpy(&m_szSendBuf[nSub], &m_pszMemData[m_lStartPos], nRead); 
		    	}
		    }
		    else
		    {
		    	fseek(m_pfCurrentFile, m_lStartPos, SEEK_SET);
		    	nRead = fread(&m_szSendBuf[nSub], sizeof(char), m_nPacketDataLen, m_pfCurrentFile);
				if (nRead < 0)
				{
					nRead = 0;
				}
			}
			nSub += nRead;
			m_lStartPos += nRead;
			break;
		}
		case SS_SendAskAck:
			m_szSendBuf[nSub] = PT_AskAck;
			nSub++;
			break;
		case SS_SendFileEnd:
		{
			m_szSendBuf[nSub] = PT_FileEnd;
			nSub++;
			long *pPos = (long *)&m_szSendBuf[nSub];
			*pPos = m_lStartPos;
			nSub += sizeof(long);
			break;
		}
		case SS_SendAllFileEnd:
			m_szSendBuf[nSub] = PT_AllFileEnd;
			nSub++;
			m_szSendBuf[nSub] = (char)m_nReturnCode;
			nSub++;
			strcpy(&m_szSendBuf[nSub], m_strReturnText);
			nSub += m_strReturnText.GetLength() + 1;
			break;
		case SS_CancelSend:
			m_szSendBuf[nSub] = PT_AskCancelSend;
			nSub++;
			break;
		case SS_StartSend:
			m_szSendBuf[nSub] = PT_StartSend;
			nSub++;
			break;
		case RS_AskNewFile:
			m_szSendBuf[nSub] = PT_SendFromStart;
			nSub++;
			break;
		case RS_AskOldFile:
		{
			m_szSendBuf[nSub] = PT_SendFromPos;
			nSub++;
			long *pPos = (long *)&m_szSendBuf[nSub];
			*pPos = m_lStartPos;
			nSub += sizeof(long);
			break;
		}
		case RS_AskNextFile:
			m_szSendBuf[nSub] = PT_NextFile;
			nSub++;
			break;
		case RS_SendAck:
			m_szSendBuf[nSub] = PT_ACK;
			nSub++;
			break;
		case RS_SendNak:
		{
			m_szSendBuf[nSub] = PT_NAK;
			nSub++;
			long *pPos = (long *)&m_szSendBuf[nSub];
			*pPos = m_lStartPos;
			nSub += sizeof(long);
			break;
		}
		case RS_SendNak2:
		{
			m_szSendBuf[nSub] = PT_NAK2;
			nSub++;
			long *pPos = (long *)&m_szSendBuf[nSub];
			*pPos = m_lStartPos;
			nSub += sizeof(long);
			break;
		}
		case RS_SendFileEndAck:
			m_szSendBuf[nSub] = PT_FileAck;
			nSub++;
			break;
		case RS_SendAllFileEndAck:
			m_szSendBuf[nSub] = PT_AllFileAck;
			nSub++;
			break;
		case RS_CancelReceive:
			m_szSendBuf[nSub] = PT_AskCancelSend;
			nSub++;
			break;
		case CS_SendRing:
			m_szSendBuf[nSub] = 0;
			nSub++;
			break;
		default:
			//TRACE("Invalid call of BuildPacket().\n");
			break;
	}
	
	if (bPassRing)
	{
		m_szSendBuf[nStartSub] |= 0x80;
		if (bHasDataToSend)
		{
			m_szSendBuf[nStartSub] |= 0x40;
		}
	}

	unsigned short *pShortInt;
	unsigned short nLen = nSub - nStartSub;
	int nNewLen;
	int nBytesPut;
	EscapePacketFlag(&m_szSendBuf[nStartSub], nLen, m_nPacketDataLen + 5, nNewLen, nBytesPut); 
	if (m_nTransferStatus == SS_SendData)
	{
		m_lStartPos -= nLen - nBytesPut;
	}
	pShortInt = (unsigned short *)&m_szSendBuf[PACKET_FLAG_NUM];
	*pShortInt = nNewLen;
	pShortInt++;
	*pShortInt = ~nNewLen;
	pShortInt++;
	*pShortInt = CRC(&m_szSendBuf[nStartSub], nNewLen);
	m_nSendPacketSize = nStartSub + nNewLen;
}

void ZModem::EscapePacketFlag(char *pszBuffer, int nLen, int cbBuffer, int & nNewLen, int & nBytesPut)
{
	int nCount = 0;
	int nOldLen = nLen;
	for (int i = 0; i < nLen && i < cbBuffer; i++)
	{
		if (pszBuffer[i] == PACKET_FLAG)
		{
			nCount++;
			if (nCount == PACKET_FLAG_NUM - 1)
			{
				//TRACE("Packet flag escaped.\n");
				int nSize = nLen;
				if (nLen > cbBuffer)
				{
					nSize = cbBuffer;
				}
				for (int j = nSize - 1; j > i; j--)
				{
					pszBuffer[j + 1] = pszBuffer[j];
				}
				i++;
				pszBuffer[i] = '\0';
				nLen++;
				nCount = 0;
			}
		}
		else
		{
			nCount = 0;
		}
	}
	nNewLen = i;
	nBytesPut = nOldLen - (nLen - i);
}

int ZModem::SendFileData()
{
	long lOldPos = m_lStartPos;
	BuildPacket(FALSE);
	int nSend = (int)(m_lStartPos - lOldPos);
	m_lDataTransmited += nSend;
	if (nSend != 0)
	{
		SendPacket();
	}
	else 
		return SD_SendEnd;
	return SD_SendContinue;
}
 
void ZModem::WritePendingData()
{
	while (!m_lsSendData.IsEmpty())
	{
		CZModemDataBuffer *pBuf = (CZModemDataBuffer *)m_lsSendData.RemoveHead();
		m_pPort->Send(pBuf->m_pszBuffer, pBuf->m_cbBuffer);
		while (!m_pPort->CanSend())
		{
			if (IsUserBreak())
			{
				delete pBuf;
				return;
			}
		}
		delete pBuf;
	}
}

void ZModem::SendPacket()
{
	if (!HasRing() && !m_pPort->IsDuplex())
	{
/*
		CZModemDataBuffer *pBuf = new CZModemDataBuffer;
		pBuf->m_pszBuffer = new char[m_nSendPacketSize];
		memcpy(pBuf->m_pszBuffer, m_szSendBuf, m_nSendPacketSize);
		pBuf->m_cbBuffer = m_nSendPacketSize;
		m_lsSendData.AddTail(pBuf);
*/
		TRACE("SendPacket: throw a packet.\n");
		return;
	} 
/*	
	if (!m_lsSendData.IsEmpty())
	{
		WritePendingData();
	}
*/
	m_pPort->Send(m_szSendBuf, m_nSendPacketSize);
} 

void ZModem::InitSend()
{
}

BOOL ZModem::IsUserBreak(BOOL bPrompt)
{
#ifndef _WIN32
	MSG msg;
	while (::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))// | PM_NOYIELD))
	{
		if (msg.message == WM_QUIT || (msg.message == WM_CLOSE && AfxGetMainWnd()->m_hWnd == msg.hwnd))
		{
			m_bCancelOperation = TRUE;
			break;
		}
		
		if (m_pPort->GetCountOfBytesInInQueue(MAX_PACKET_SIZE / 4 + 1) > MAX_PACKET_SIZE / 4)
		{
			break;
		}

		AfxGetApp()->PumpMessage();
		if (m_bCancelOperation)
		{
			break;
		}
		AfxGetApp()->OnIdle(0);
	}
#else
	if ((!m_bHasRing || m_pPort->IsDuplex()) && m_pPort->GetCountOfBytesInInQueue(1) == 0)
	{
		Sleep(10);
	}
#endif
	if (m_bCancelOperation)
	{
		return TRUE;
	}


	if (bPrompt && m_pPromptProc != NULL && m_nTransferStatus >= RS_InitReceive)
	{
		CTransmitStatus status;
		status.m_bSend = FALSE; 
		status.m_dwFileID = m_lSessionID;
		status.m_pszData = m_pszMemData;
		status.m_lCurFilePos = m_lMemData;
		status.m_lDataTransmited = m_lDataTransmited;
		status.m_lDataTotal = m_lDataTotal;
		(*m_pPromptProc)(m_pUserData, &status);
	}
	
	return FALSE;
}

int ZModem::TreateReceiveFileName()
{
	int nRet;
	int nSub = 1;

	if (m_pfCurrentFile != NULL)
	{
		fclose(m_pfCurrentFile);
		m_pfCurrentFile = NULL;
	}
	if (m_pszMemData != NULL)
	{
		delete [] m_pszMemData;
		m_pszMemData = NULL; 
		m_lMemAlloc = 0;
		m_lMemData = 0;
	}

	if (m_szReceiveBuf[nSub] == '#')
	{
		m_strFileName = &m_szReceiveBuf[nSub];
		m_bMemFile = TRUE;
		char *pszAddr;
		long lSize;
		long lAlloc;
		m_lSessionID = 0;
		GetMemFileInfo(m_strFileName, pszAddr, lSize, lAlloc, m_lSessionID);
	}
	else
	{
		if (m_bServer)
		{
#ifdef _WIN32
			char szFile[MAX_PATH];
			GetTempPath(sizeof(szFile), szFile);
			GetTempFileName(szFile, "$req", 0, szFile);
			m_strFileName = szFile;
#else
			char szFile[145];
			BYTE bDrive = GetTempDrive(0);
			GetTempFileName(bDrive, "$req", 0, szFile);
			m_strFileName = szFile;
#endif 
		}
		else
		{
			m_strFileName = m_strReceiveFilePath;
			m_strFileName += &m_szReceiveBuf[nSub];
			char *psz = &m_szReceiveBuf[nSub];
			for (; *psz != '\0' && *psz != '\\'; psz++);
			if (*psz == '\\')
			{
				CString strDir;
				strDir = m_strReceiveFilePath + '\\';
				*psz = '\0';
				strDir += &m_szReceiveBuf[nSub];
				*psz = '\\';
				if (_access(strDir, 0) != 0)
				{
					_mkdir(strDir);
				}
			}
		}
		m_bMemFile = FALSE;
	}
	nSub += strlen(&m_szReceiveBuf[nSub]) + 1;
	int nYear;
	int nMonth;
	int nDay;
	int nHour;
	int nMin;
	int nSec;
	sscanf(&m_szReceiveBuf[nSub], "%d/%d/%d %d:%d:%d", &nYear, &nMonth, &nDay,
		&nHour, &nMin, &nSec);
	CTime tmFile(nYear, nMonth, nDay, nHour, nMin, nSec);
	m_tmFile = tmFile;
	nSub += strlen(&m_szReceiveBuf[nSub]) + 1;
	long lFileLength;
	sscanf(&m_szReceiveBuf[nSub], "%lx", &lFileLength);
	nSub += strlen(&m_szReceiveBuf[nSub]) + 1;
	sscanf(&m_szReceiveBuf[nSub], "%lx", &m_lDataTotal);
	nSub += strlen(&m_szReceiveBuf[nSub]) + 1;
	sscanf(&m_szReceiveBuf[nSub], "%x", &m_nTransmitFileNum);	
	
	if (m_bMemFile)
	{
		m_lStartPos = 0;
		if (lFileLength > 0)
		{
			m_pszMemData = new char[lFileLength];
			m_lMemData = 0;
			m_lMemAlloc = lFileLength;
		}
		m_nFileAttrib = TFN_NewFile;
		return TFN_NewFile;
	}
		
	nRet = TFN_NewFile;
	if (_access(m_strFileName, 0) == 0)
	{
		struct _stat fs;
		_stat(m_strFileName, &fs);
		CTimeSpan tmDiff;
		tmDiff = tmFile - (CTime)fs.st_mtime;
		if (labs(tmDiff.GetTotalSeconds()) <= 1)
		{
			if (lFileLength == fs.st_size)
			{
				nRet = TFN_ExistFile;
			}
			else if (lFileLength > fs.st_size)
			{
				nRet = TFN_OldFile;
			}
		}
	}
	
	if (nRet == TFN_NewFile)	
	{
		if ((m_pfCurrentFile = fopen(m_strFileName, "wb")) == NULL)
		{
			nRet = TFN_FileError;
		}
		else
		{
			m_lStartPos = 0;
		}
	}
	else if (nRet == TFN_OldFile)
	{
		if ((m_pfCurrentFile = fopen(m_strFileName, "ab")) == NULL)
		{
			nRet = TFN_FileError;
		}
		else
		{
			fseek(m_pfCurrentFile, 0, SEEK_END);
			m_lStartPos = ftell(m_pfCurrentFile);
		}
	}
	m_nFileAttrib = nRet;
	return nRet;
}

int ZModem::SaveDataToFile(const char *pszBuffer, int cbBuffer)
{
	int nWrite;
	if (m_bMemFile)
	{
		if (m_pszMemData == NULL)
		{
			m_pszMemData = new char[2 * MAX_PACKET_DATA_LEN];
			m_lMemData = 0;
			m_lMemAlloc = 2 * MAX_PACKET_DATA_LEN;
		}
		else if (m_lMemData + cbBuffer > m_lMemAlloc)
		{
			char *psz = m_pszMemData;
			m_pszMemData = new char[m_lMemAlloc + 2 * MAX_PACKET_DATA_LEN];
			m_lMemAlloc += 2 * MAX_PACKET_DATA_LEN;
			memcpy(m_pszMemData, psz, (int)m_lMemData);
			delete [] psz;			
		}
		memcpy(&m_pszMemData[m_lMemData], pszBuffer, cbBuffer);
		m_lMemData += cbBuffer;
		nWrite = cbBuffer;
	}
	else
	{
		nWrite = fwrite(pszBuffer, sizeof(char), cbBuffer, m_pfCurrentFile);
	}
	m_lDataTransmited += nWrite;
	return nWrite;
}

