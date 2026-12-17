"""The functions in an image linked with /LTCG, presented like the ones in an object file (coff.Object), so the same
comparison works on both. Names come from the linker's map file; the image's relocations say where addresses are."""
import bisect, re, struct

import capstone

from coff import Symbol

MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


class Image:
    def __init__(self, dll, mapfile):
        import pefile
        pe = pefile.PE(dll, fast_load=True)
        pe.parse_data_directories([pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]])
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.mem = pe.get_memory_mapped_image()
        self.rel = sorted(self.base + e.rva for b in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", []) for e in b.entries if e.type == 3)
        self.sections, self._bounds = [None], []
        for i, s in enumerate(pe.sections, 1):
            lo = self.base + s.VirtualAddress
            n = max(s.Misc_VirtualSize, 1)
            self.sections.append((s.Name.rstrip(b"\0").decode(), self.mem[lo - self.base:lo - self.base + n], [], s.Characteristics))
            self._bounds.append((lo, lo + n, i))
        self.tls = next((lo for lo, _hi, i in self._bounds if self.sections[i][0] == ".tls"), None)
        self.names = {}
        for m in re.finditer(r"^ [0-9a-f]{4}:[0-9a-f]{8} {7}(\S+) +([0-9a-f]{8}) (f?)", open(mapfile, encoding="latin1").read(), re.M):
            va = int(m.group(2), 16)
            if va >= self.base + 0x1000:
                self.names.setdefault(va, (m.group(1), m.group(3) == "f"))
        self.starts = sorted(self.names)
        self.symbols = {}
        for i, va in enumerate(self.starts):
            lo, _hi, sec = self._where(va) or (va, 0, 0)
            s = Symbol()
            s.name, fn = self.names[va]
            s.value, s.section, s.type, s.cls = va - lo, sec, 0x20 if fn else 0, 2
            self.symbols[va] = s
        for lo, _hi, i in self._bounds:
            rel = []
            for r in self.rel[bisect.bisect_left(self.rel, lo):bisect.bisect_left(self.rel, _hi)]:
                if not self.sections[i][3] & 0x20:
                    t = struct.unpack_from("<I", self.mem, r - self.base)[0]
                    s, add = self._symbol(t)
                    rel.append((r - lo, t, 6))
                    self.symbols.setdefault(t, s if add == 0 else self._plain(t))
            n, raw, _r, ch = self.sections[i]
            raw = bytearray(raw)
            for o, _t, _k in rel:
                raw[o:o + 4] = b"\0" * 4
            self.sections[i] = (n, bytes(raw), rel, ch)
        self.functions = {}
        for va in self.starts:
            name, fn = self.names[va]
            w = self._where(va)
            if fn and w and self.sections[w[2]][0] not in (".stub",) and name not in self.functions:
                self.functions[name] = Code(self, va)

    def _where(self, va):
        return next((b for b in self._bounds if b[0] <= va < b[1]), None)

    def _plain(self, va):
        lo, _hi, sec = self._where(va) or (va, 0, 0)
        s = Symbol()
        s.name, s.value, s.section, s.type, s.cls = "g_%08x_here" % va, va - lo, sec, 0, 3
        return s

    def _symbol(self, va):
        """(symbol, offset) an address belongs to."""
        i = bisect.bisect_right(self.starts, va) - 1
        w = self._where(va)
        if w and i >= 0 and self.starts[i] >= w[0]:
            return self.symbols.get(self.starts[i]) or self._plain(va), va - self.starts[i]
        return self._plain(va), 0


class Code:
    trimmed = True                       # int3 at the end was cut off: it could be padding or the function's own

    def __init__(self, im, va):
        self.obj, self.va, self.sym = im, va, im.symbols[va]
        self.name = self.sym.name
        self._bytes = None

    def _load(self):
        im, va = self.obj, self.va
        i = bisect.bisect_right(im.starts, va)
        end = im.starts[i] if i < len(im.starts) else va
        w = im._where(va)
        if end <= va or end > w[1]:
            end = w[1]
        raw = im.mem[va - im.base:end - im.base].rstrip(b"\xcc")
        b, rel = bytearray(raw), {}
        for r in im.rel[bisect.bisect_left(im.rel, va):bisect.bisect_left(im.rel, va + len(raw))]:
            o = r - va
            t = struct.unpack_from("<I", raw, o)[0]
            if va <= t < va + len(raw):
                s, add = self.sym, t - va
            else:
                s, add = im._symbol(t)
            rel[o] = (6, s)
            struct.pack_into("<i", b, o, add)
        for i in MD.disasm(bytes(raw), va):
            if i.size == 5 and i.bytes[0] in (0xE8, 0xE9):
                t = int(i.op_str, 16)
                o = i.address + 1 - va
                if t == va:
                    rel[o] = (20, self.sym); struct.pack_into("<i", b, o, 0)
                elif not va <= t < va + len(raw):
                    s, add = im._symbol(t)
                    rel[o] = (20, s); struct.pack_into("<i", b, o, add)
        self._bytes, self._rel = bytes(b), rel

    @property
    def bytes(self):
        if self._bytes is None:
            self._load()
        return self._bytes

    @property
    def rel(self):
        if self._bytes is None:
            self._load()
        return self._rel
