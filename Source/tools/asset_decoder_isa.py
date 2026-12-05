"""Pinned libdeflate CPU-dispatched kernels; public entry points stay on the baseline."""
ASSET_KERNEL_OBJECTS={
    'crc32_x86_pclmulqdq':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_pclmulqdq_avx':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_vpclmulqdq_avx2':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_vpclmulqdq_avx512_vl256':'267-libdeflate-lib-crc32.obj',
    'crc32_x86_vpclmulqdq_avx512_vl512':'267-libdeflate-lib-crc32.obj',
    'deflate_decompress_bmi2':'266-libdeflate-lib-deflate_decompress.obj',
}
def guarded_asset_kernel(name,instructions,origin=None):
    expected=ASSET_KERNEL_OBJECTS.get(name)
    if not expected or (origin is not None and not origin.lower().endswith(expected)):return False
    if name=='deflate_decompress_bmi2':
        return all(m in {'bzhi','mulx','pdep','pext','rorx','sarx','shlx','shrx'}for m in instructions)
    return all(m.startswith(('vp','vmovd','vinserti','vextracti','pclmul'))for m in instructions)
