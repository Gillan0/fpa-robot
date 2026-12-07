
/*

byte buffer[] = {
    0x32, 0x16, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

*/

/**
 * Writes data on an RFID tag 
 * 
 */
bool write(
  byte writingBlock,
  byte* writeBuffer, 
  MFRC522::MIFARE_Key& key,  
  MFRC522& mfrc522
) {

  byte writeBufferSize = sizeof(writeBuffer);
  
  // Authentification for color block
  MFRC522::StatusCode auth_status = mfrc522.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A, 
    writingBlock, 
    key, 
    &(mfrc522.uid)
  );
  
  if (auth_status != MFRC522::STATUS_OK) {
    return false;
  }

  MFRC522::StatusCode write_status = mfrc522.MIFARE_Write(
    writingBlock, 
    writeBuffer, 
    &writeBufferSize
  );
    
  return  (write_status == MFRC522::STATUS_OK) 
   
}