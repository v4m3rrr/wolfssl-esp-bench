#ifndef BENCH_KEYS_H
#define BENCH_KEYS_H

extern const unsigned char test_msg[];
extern const unsigned int test_msg_len;

#if defined HAVE_FALCON
extern const unsigned char falcon1_priv[];
extern const unsigned int falcon1_priv_len;
extern const unsigned char falcon1_pub[];
extern const unsigned int falcon1_pub_len;
extern const unsigned char falcon1_sig[];
extern const unsigned int falcon1_sig_len;

extern const unsigned char falcon5_priv[];
extern const unsigned int falcon5_priv_len;
extern const unsigned char falcon5_pub[];
extern const unsigned int falcon5_pub_len;
extern const unsigned char falcon5_sig[];
extern const unsigned int falcon5_sig_len;
#endif

#if defined WOLFSSL_HAVE_MLDSA
extern const unsigned char mldsa44_priv[];
extern const unsigned int mldsa44_priv_len;
extern const unsigned char mldsa44_pub[];
extern const unsigned int mldsa44_pub_len;
extern const unsigned char mldsa44_sig[];
extern const unsigned int mldsa44_sig_len;

extern const unsigned char mldsa65_priv[];
extern const unsigned int mldsa65_priv_len;
extern const unsigned char mldsa65_pub[];
extern const unsigned int mldsa65_pub_len;
extern const unsigned char mldsa65_sig[];
extern const unsigned int mldsa65_sig_len;

extern const unsigned char mldsa87_priv[];
extern const unsigned int mldsa87_priv_len;
extern const unsigned char mldsa87_pub[];
extern const unsigned int mldsa87_pub_len;
extern const unsigned char mldsa87_sig[];
extern const unsigned int mldsa87_sig_len;
#endif

#if defined WOLFSSL_HAVE_SLHDSA
extern const unsigned char slhdsa_shake_128S_priv[];
extern const unsigned int slhdsa_shake_128S_priv_len;
extern const unsigned char slhdsa_shake_128S_pub[];
extern const unsigned int slhdsa_shake_128S_pub_len;
extern const unsigned char slhdsa_shake_128S_sig[];
extern const unsigned int slhdsa_shake_128S_sig_len;

extern const unsigned char slhdsa_shake_128F_priv[];
extern const unsigned int slhdsa_shake_128F_priv_len;
extern const unsigned char slhdsa_shake_128F_pub[];
extern const unsigned int slhdsa_shake_128F_pub_len;
extern const unsigned char slhdsa_shake_128F_sig[];
extern const unsigned int slhdsa_shake_128F_sig_len;

extern const unsigned char slhdsa_shake_192S_priv[];
extern const unsigned int slhdsa_shake_192S_priv_len;
extern const unsigned char slhdsa_shake_192S_pub[];
extern const unsigned int slhdsa_shake_192S_pub_len;
extern const unsigned char slhdsa_shake_192S_sig[];
extern const unsigned int slhdsa_shake_192S_sig_len;

extern const unsigned char slhdsa_shake_192F_priv[];
extern const unsigned int slhdsa_shake_192F_priv_len;
extern const unsigned char slhdsa_shake_192F_pub[];
extern const unsigned int slhdsa_shake_192F_pub_len;
extern const unsigned char slhdsa_shake_192F_sig[];
extern const unsigned int slhdsa_shake_192F_sig_len;

extern const unsigned char slhdsa_shake_256S_priv[];
extern const unsigned int slhdsa_shake_256S_priv_len;
extern const unsigned char slhdsa_shake_256S_pub[];
extern const unsigned int slhdsa_shake_256S_pub_len;
extern const unsigned char slhdsa_shake_256S_sig[];
extern const unsigned int slhdsa_shake_256S_sig_len;

extern const unsigned char slhdsa_shake_256F_priv[];
extern const unsigned int slhdsa_shake_256F_priv_len;
extern const unsigned char slhdsa_shake_256F_pub[];
extern const unsigned int slhdsa_shake_256F_pub_len;
extern const unsigned char slhdsa_shake_256F_sig[];
extern const unsigned int slhdsa_shake_256F_sig_len;

extern const unsigned char slhdsa_sha2_128S_priv[];
extern const unsigned int slhdsa_sha2_128S_priv_len;
extern const unsigned char slhdsa_sha2_128S_pub[];
extern const unsigned int slhdsa_sha2_128S_pub_len;
extern const unsigned char slhdsa_sha2_128S_sig[];
extern const unsigned int slhdsa_sha2_128S_sig_len;

extern const unsigned char slhdsa_sha2_128F_priv[];
extern const unsigned int slhdsa_sha2_128F_priv_len;
extern const unsigned char slhdsa_sha2_128F_pub[];
extern const unsigned int slhdsa_sha2_128F_pub_len;
extern const unsigned char slhdsa_sha2_128F_sig[];
extern const unsigned int slhdsa_sha2_128F_sig_len;

extern const unsigned char slhdsa_sha2_192S_priv[];
extern const unsigned int slhdsa_sha2_192S_priv_len;
extern const unsigned char slhdsa_sha2_192S_pub[];
extern const unsigned int slhdsa_sha2_192S_pub_len;
extern const unsigned char slhdsa_sha2_192S_sig[];
extern const unsigned int slhdsa_sha2_192S_sig_len;

extern const unsigned char slhdsa_sha2_192F_priv[];
extern const unsigned int slhdsa_sha2_192F_priv_len;
extern const unsigned char slhdsa_sha2_192F_pub[];
extern const unsigned int slhdsa_sha2_192F_pub_len;
extern const unsigned char slhdsa_sha2_192F_sig[];
extern const unsigned int slhdsa_sha2_192F_sig_len;

extern const unsigned char slhdsa_sha2_256S_priv[];
extern const unsigned int slhdsa_sha2_256S_priv_len;
extern const unsigned char slhdsa_sha2_256S_pub[];
extern const unsigned int slhdsa_sha2_256S_pub_len;
extern const unsigned char slhdsa_sha2_256S_sig[];
extern const unsigned int slhdsa_sha2_256S_sig_len;

extern const unsigned char slhdsa_sha2_256F_priv[];
extern const unsigned int slhdsa_sha2_256F_priv_len;
extern const unsigned char slhdsa_sha2_256F_pub[];
extern const unsigned int slhdsa_sha2_256F_pub_len;
extern const unsigned char slhdsa_sha2_256F_sig[];
extern const unsigned int slhdsa_sha2_256F_sig_len;
#endif

#if defined WOLFSSL_HAVE_MLKEM
extern const unsigned char mlkem512_priv[];
extern const unsigned int mlkem512_priv_len;
extern const unsigned char mlkem512_pub[];
extern const unsigned int mlkem512_pub_len;
extern const unsigned char mlkem512_ct[];
extern const unsigned int mlkem512_ct_len;

extern const unsigned char mlkem768_priv[];
extern const unsigned int mlkem768_priv_len;
extern const unsigned char mlkem768_pub[];
extern const unsigned int mlkem768_pub_len;
extern const unsigned char mlkem768_ct[];
extern const unsigned int mlkem768_ct_len;

extern const unsigned char mlkem1024_priv[];
extern const unsigned int mlkem1024_priv_len;
extern const unsigned char mlkem1024_pub[];
extern const unsigned int mlkem1024_pub_len;
extern const unsigned char mlkem1024_ct[];
extern const unsigned int mlkem1024_ct_len;
#endif

#endif // BENCH_KEYS_H
