"""Exact identities for the additionally CPU/OS-guarded skin helper kernels.

The caller admits FMA only after cpu_compute_policy.h checks CPUID and XCR0.
The admission kernel additionally requires skin_avx2_admission::available().
Keep this separate from general renderer code and the ordinary AVX2 kernels.
"""
import re

_ELF_SUFFIX = (
    'EEEbPKhRKSt6vectorINS2_10SkinMatrixESaIS7_EEPfPKfjb'
    'RNS2_10SkinRejectERjRSt5arrayIjLm4EERm'
)
_ELF_COMPARE = {
    '_ZN2nx3nvn6replay12_GLOBAL__N_130compare_cpu_skin_repeat_jointsILb'
    + tangent + _ELF_SUFFIX + 'b' for tangent in ('0', '1')
}
_ELF_ADMISSION = (
    '_ZN2nx3nvn6replay12_GLOBAL__N_127run_cpu_skin_avx2_admissionILb0'
    + _ELF_SUFFIX
)
_PE_COMPARE = re.compile(
    r'^\?\?\$compare_cpu_skin_repeat_joints@\$0[AB]@@\?A0x[0-9A-Fa-f]+'
    r'@replay@nvn@nx@@.+@Z$'
)
_PE_ADMISSION = re.compile(
    r'^\?\?\$run_cpu_skin_avx2_admission@\$0A@@\?A0x[0-9A-Fa-f]+'
    r'@replay@nvn@nx@@.+@Z$'
)
_FMA3 = re.compile(r'^vf(?:madd|msub|nmadd|nmsub|maddsub|msubadd)(?:132|213|231)(?:ps|pd|ss|sd)$')
_ADMISSION_AVX2 = {
    'vpbroadcastd', 'vinserti128', 'vpand', 'vpcmpgtd', 'vpshufd',
    'vbroadcastsd', 'vbroadcastss', 'vpmaxud', 'vpcmpeqd',
}


def guarded_skin_kernel(name, instructions, origin=None, *, too_new=False):
    """Accept only reviewed helper identities, ISA subsets and PE origins."""
    if too_new or not instructions:
        return False
    if origin is None:
        compare = name in _ELF_COMPARE
        admission = name == _ELF_ADMISSION
    else:
        if not origin.lower().endswith('210-written-candidate.obj'):
            return False
        catch = re.fullmatch(r'\?catch\$[0-9]+@\?0\?(\?\?\$compare_cpu_skin_repeat_joints.+@Z)@4HA', name)
        compare = bool(_PE_COMPARE.fullmatch(catch[1] if catch else name))
        admission = bool(_PE_ADMISSION.fullmatch(name))
    if not compare and not admission:
        return False
    return all(_FMA3.fullmatch(mnemonic) or
               (admission and mnemonic in _ADMISSION_AVX2)
               for mnemonic in instructions)
