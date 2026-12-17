#ifndef CRYPTO_H
#define CRYPTO_H

int aes_encrypt(char* plaintext, int plaintext_len, char* key, char* iv, char* out, int* out_len);
int aes_decrypt(char* ciphertext, int ciphertext_len, char* key, char* iv, char* out, int* out_len);

#endif