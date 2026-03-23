#ifndef MINING_H_
#define MINING_H_

#include "stratum_api.h"

typedef struct
{
    uint32_t version;
    uint32_t version_mask;
    uint8_t prev_block_hash[32];
    uint8_t merkle_root[32];
    uint32_t ntime;
    uint32_t target; // aka difficulty, aka nbits
    uint32_t starting_nonce;

    uint8_t num_midstates;
    uint8_t midstate[32];
    uint8_t midstate1[32];
    uint8_t midstate2[32];
    uint8_t midstate3[32];
    // Raw SHA256 midstates (not word-reversed) for nonce verification
    uint8_t midstate_raw[32];
    uint8_t midstate1_raw[32];
    uint8_t midstate2_raw[32];
    uint8_t midstate3_raw[32];
    uint32_t pool_diff;
    char *jobid;
    char *extranonce2;
} bm_job;

// Cache for precomputed coinbase and block header binary data
typedef struct {
    uint8_t *coinbase_1_bin;                     // Pre-converted coinbase_1 binary
    size_t coinbase_1_bin_len;
    uint8_t *extranonce_bin;                     // Pre-converted extranonce binary
    size_t extranonce_bin_len;
    uint8_t *coinbase_2_bin;                     // Pre-converted coinbase_2 binary
    size_t coinbase_2_bin_len;
    uint8_t prev_block_hash_bin[32];             // Pre-converted prev_block_hash (endian-swapped)
    bool valid;
} work_cache_t;

void free_bm_job(bm_job *job);

void calculate_coinbase_tx_hash(const char *coinbase_1, const char *coinbase_2,
                                const char *extranonce, const char *extranonce_2, uint8_t dest[32]);

void calculate_merkle_root_hash(const uint8_t coinbase_tx_hash[32], const uint8_t merkle_branches[][32], const int num_merkle_branches, uint8_t dest[32]);

void construct_bm_job(mining_notify *params, const uint8_t merkle_root[32], const uint32_t version_mask, const uint32_t difficulty, bm_job* new_job);

// Optimized version using pre-converted prev_block_hash
void construct_bm_job_cached(mining_notify *params, const uint8_t merkle_root[32], const uint32_t version_mask,
                              const uint32_t difficulty, const uint8_t prev_block_hash_bin[32], bm_job *new_job);

double test_nonce_value(const bm_job *job, const uint32_t nonce, const uint32_t rolled_version);

void extranonce_2_generate(uint64_t extranonce_2, uint32_t length, char dest[static length * 2 + 1]);

uint32_t increment_bitmask(const uint32_t value, const uint32_t mask);

// Work cache management
void work_cache_init(work_cache_t *cache);
void work_cache_update(work_cache_t *cache, const mining_notify *notification, const char *extranonce_str);
void work_cache_free(work_cache_t *cache);

// Optimized coinbase hash using cached SHA256 prefix
void calculate_coinbase_tx_hash_cached(const work_cache_t *cache, uint64_t extranonce_2,
                                        uint32_t extranonce_2_len, uint8_t dest[32]);

#endif /* MINING_H_ */