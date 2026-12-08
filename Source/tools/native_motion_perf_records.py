"""Read the public present-capture ABI without a private executable symbol map.

The official Windows 1.2.2 archive has no map. Never pair it with a Beta map.
Capture is append-only; payload/sequence publish before the committed count.
"""
import math
import statistics
import struct

HEADER = struct.Struct('<QIIQQIIqQQ')
ENTRY = struct.Struct('<qqQiI')
MAGIC = 0x3146504143544143
CAPACITY = 131072
assert HEADER.size == 64 and ENTRY.size == 32


def header(raw, pid):
    magic, version, stride, frequency, start, owner, capacity, count, _, _ = HEADER.unpack(raw)
    assert magic == MAGIC and version == 1 and stride == ENTRY.size, 'Unknown present capture ABI'
    assert owner == pid and capacity == CAPACITY and frequency > 0, 'Wrong capture owner or clock'
    assert 0 <= count < capacity, 'Capture exhausted or invalid'
    return dict(frequency=frequency, start_qpc=start, capacity=capacity, count=count)


def summarize(blob, first_index, frequency, begin, end):
    assert len(blob) % ENTRY.size == 0 and frequency > 0 and end > begin
    rows = list(ENTRY.iter_unpack(blob))
    assert rows and [r[0] for r in rows] == list(range(first_index + 1, first_index + len(rows) + 1)), 'Missing or incoherent presents'
    assert all(b[1] > a[1] and b[2] > a[2] for a, b in zip(rows, rows[1:])), 'Present clock/counter did not advance'
    rows = [r for r in rows if begin <= r[1] < end]
    assert len(rows) >= 3, 'Insufficient in-window presents'
    assert all(r[3] == 0 for r in rows), 'A sampled Vulkan present failed or required swapchain recreation'
    span = (rows[-1][1] - rows[0][1]) / frequency
    duration = (end - begin) / frequency
    coverage = span / duration
    assert coverage >= .98, ('Incomplete wall-clock sample', coverage)
    intervals = [(b[1] - a[1]) * 1000 / frequency for a, b in zip(rows, rows[1:])]
    ordered = sorted(intervals)
    percentile = lambda p: ordered[max(0, math.ceil(p * len(ordered)) - 1)]
    return dict(presents=len(rows), duration_s=duration, span_s=span,
                sample_coverage=coverage, fps=(len(rows) - 1) / span,
                median_ms=statistics.median(intervals), p95_ms=percentile(.95),
                p99_ms=percentile(.99), max_ms=max(intervals))
