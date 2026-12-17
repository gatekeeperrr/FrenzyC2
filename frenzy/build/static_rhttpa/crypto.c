
#include <string.h>
#pragma comment(lib, "bcrypt.lib")
#include "crypto.h"
#include <stdio.h>
#include <windows.h>
#include <ntstatus.h>
#include <bcrypt.h>


int aes_encrypt(char* plaintext, int plaintext_len, char* key, char* iv, char* out, int* out_len) {
    BCRYPT_ALG_HANDLE hAlg;
    BCRYPT_KEY_HANDLE hKey;
    char iv_copy[16];
    memcpy(iv_copy, iv, 16);  // BCrypt modifiziert den IV

    BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, NULL, 0); // opens aes algorythm
    BCryptSetProperty(hAlg, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_CBC, sizeof(BCRYPT_CHAIN_MODE_CBC), 0); // cypher block chaining
    BCryptGenerateSymmetricKey(hAlg, &hKey, NULL, 0, key, 16, 0); // creates aes key

    ULONG result;
    BCryptEncrypt(hKey, plaintext, plaintext_len, NULL, iv_copy, 16, out, *out_len, &result, BCRYPT_BLOCK_PADDING);
    *out_len = result;

    BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);
    return 0;
}

int aes_decrypt(char* ciphertext, int ciphertext_len, char* key, char* iv, char* out, int* out_len) {
    BCRYPT_ALG_HANDLE hAlg;
    BCRYPT_KEY_HANDLE hKey;
    char iv_copy[16];
    memcpy(iv_copy, iv, 16);

    BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, NULL, 0);
    BCryptSetProperty(hAlg, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_CBC, sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    BCryptGenerateSymmetricKey(hAlg, &hKey, NULL, 0, key, 16, 0);

    ULONG result;
    BCryptDecrypt(hKey, ciphertext, ciphertext_len, NULL, iv_copy, 16, out, *out_len, &result, BCRYPT_BLOCK_PADDING);
    *out_len = result;

    BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);
    return 0;
}