"""Pinned decoder CPU-dispatched kernels; public entry points stay on the baseline."""
ASSET_KERNEL_OBJECTS={
    'crc32_x86_pclmulqdq':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_pclmulqdq_avx':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_vpclmulqdq_avx2':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_vpclmulqdq_avx512_vl256':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_vpclmulqdq_avx512_vl512':'267-libdeflate-lib-crc32.obj',
    'deflate_decompress_bmi2':'266-libdeflate-lib-deflate_decompress.obj',
}
# Exact local ELF identities from zstddeclib.c's target("lzcnt,bmi,bmi2")
# bodies. The context enables them only after checking all three CPU features.
# Public/default functions, arbitrary *_bmi2 names and PE objects stay rejected.
ZSTD_ELF_KERNELS=frozenset({
    '_ZL23HUF_readStats_body_bmi2PhmPjS0_S0_PKvmPvm',
    '_ZL43HUF_decompress1X2_usingDTable_internal_bmi2PvmPKvmPKj',
    '_ZL43HUF_decompress1X1_usingDTable_internal_bmi2PvmPKvmPKj',
    '_ZL43HUF_decompress4X2_usingDTable_internal_fastPvmPKvmPKjPFvP22HUF_DecompressFastArgsE',
    '_ZL43HUF_decompress4X2_usingDTable_internal_bmi2PvmPKvmPKj',
    '_ZL43HUF_decompress4X1_usingDTable_internal_fastPvmPKvmPKjPFvP22HUF_DecompressFastArgsE',
    '_ZL43HUF_decompress4X1_usingDTable_internal_bmi2PvmPKvmPKj',
    '_ZL33ZSTD_decompressSequencesLong_bmi2P11ZSTD_DCtx_sPvmPKvmi17ZSTD_longOffset_e',
    '_ZL43ZSTD_decompressSequencesSplitLitBuffer_bmi2P11ZSTD_DCtx_sPvmPKvmi17ZSTD_longOffset_e',
    '_ZL29ZSTD_decompressSequences_bmi2P11ZSTD_DCtx_sPvmPKvmi17ZSTD_longOffset_e',
    '_ZL28ZSTD_buildFSETable_body_bmi2P14ZSTD_seqSymbolPKsjPKjPKhjPvm',
})
ZSTD_TARGET_INSTRUCTIONS=frozenset({
    'andn','bextr','blsi','blsmsk','blsr',  # BMI1
    'bzhi','mulx','pdep','pext','rorx','sarx','shlx','shrx',  # BMI2
    'lzcnt',
})

def guarded_asset_kernel(name,instructions,origin=None):
    if name in ZSTD_ELF_KERNELS:
        return origin is None and bool(instructions) and all(m in ZSTD_TARGET_INSTRUCTIONS for m in instructions)
    expected=ASSET_KERNEL_OBJECTS.get(name)
    if not expected or (origin is not None and not origin.lower().endswith(expected)):return False
    if name=='deflate_decompress_bmi2':
        return all(m in {'bzhi','mulx','pdep','pext','rorx','sarx','shlx','shrx'}for m in instructions)
    return all(m.startswith(('vp','vmovd','vinserti','vextracti','pclmul'))for m in instructions)
