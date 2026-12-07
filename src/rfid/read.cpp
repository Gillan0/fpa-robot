bool read(
    byte block,
    byte* output,
    MFRC522::MIFARE_Key& key,
    MFRC522& mfrc522
) {
    byte readBuffer[18];
    byte readBufferSize = sizeof(readBuffer);

    // Check output buffer
    if (output == nullptr) {
        return false;
    }

    // Authentification for color block
    MFRC522::StatusCode auth_status = mfrc522.PCD_Authenticate(
        MFRC522::PICC_CMD_MF_AUTH_KEY_A, 
        block, 
        &key, 
        &(mfrc522.uid)
    );

    if (auth_status != MFRC522::STATUS_OK) {
        Serial.print("Authentication failed: ");
        Serial.println(mfrc522.GetStatusCodeName(auth_status));
        
        mfrc522.PCD_StopCrypto1();

        return false;
    }

    // Read block
    MFRC522::StatusCode read_status = mfrc522.MIFARE_Read(
        block, 
        readBuffer, 
        &readBufferSize
    );
    if (read_status != MFRC522::STATUS_OK) {
        return false;
    }

    memcpy(output, readBuffer, 16);
    return true;
}