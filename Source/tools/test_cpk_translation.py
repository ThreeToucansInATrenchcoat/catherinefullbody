"""Check additive CPK conversion without proprietary game data."""
from pathlib import Path
import tempfile
from cpk_translation import archive, merge, read_table, write_table


def main():
    with tempfile.TemporaryDirectory(prefix='catherine-cpk-') as temporary:
        folder = Path(temporary)
        # Include a nested directory: sorting (directory, filename) changes
        # these original row positions and breaks the native binder's index.
        rows = [
            dict(DirName='event_E/first', FileName='one.bin', FileSize=3,
                 ExtractSize=3, FileOffset=2048, ID=5),
            dict(DirName='event_E', FileName='event_skiphelp_sp2.spd', FileSize=3,
                 ExtractSize=3, FileOffset=4096, ID=2),
        ]
        schema = [('DirName', 10), ('FileName', 10), ('FileSize', 4),
                  ('ExtractSize', 4), ('FileOffset', 6), ('ID', 4)]
        header_schema = [('TocOffset', 6), ('ContentOffset', 6),
                         ('ContentSize', 6), ('TocSize', 6), ('Files', 4),
                         ('Align', 2), ('Sorted', 4)]
        toc = write_table(b'TOC ', 255, 'CpkTocInfo', schema, rows)
        meta = dict(TocOffset=2048, ContentOffset=4096, ContentSize=4096,
                    TocSize=len(toc), Files=2, Align=2048, Sorted=1)
        header = write_table(b'CPK ', 255, 'CpkHeader', header_schema, [meta])
        original = bytearray(8192)
        original[:len(header)] = header
        original[2048:2048+len(toc)] = toc
        original[4096:4099] = b'old'
        original[6144:6147] = b'old'
        (folder/'base.cpk').write_bytes(original)
        translated = original.copy()
        translated[6144:6147] = b'new'
        (folder/'patch.cpk').write_bytes(translated)
        aliases = merge(folder/'base.cpk', folder/'patch.cpk', folder/'out.cpk')
        header, output, base = archive(folder/'out.cpk')
        assert header[4][0]['Sorted'] == 0
        assert output[4][:2] == rows, 'original lookup rows were reordered'
        assert len(aliases) == 1
        assert output[4][2]['DirName'] == 'russian/event_E'
        with (folder/'out.cpk').open('rb') as stream:
            for row, expected in zip(output[4], [b'old', b'old', b'new']):
                stream.seek(base+row['FileOffset'])
                assert stream.read(row['FileSize']) == expected
    print('PASS: original CPK lookup rows/payloads preserved, independent alias, unsorted binder flag.')


if __name__ == '__main__':
    main()
