import os, re, subprocess, sys, glob

ROOT = os.path.dirname(os.path.abspath(__file__))
CL = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(ROOT))), "portal", "tools", "msvc71", "bin", "cl.exe")
# ROOT = .../work/research/compiler2 ; repo = ../../../
REPO = os.path.dirname(os.path.dirname(os.path.dirname(ROOT)))
CL = os.path.join(REPO, "portal", "tools", "msvc71", "bin", "cl.exe")
BASE = ["/nologo", "/c", "/O2", "/Ot", "/Oy", "/Gd", "/GR", "/EHsc", "/Zp4", "/FAcs"]

def compile_one(src, gflag, outdir):
    os.makedirs(outdir, exist_ok=True)
    stem = os.path.splitext(os.path.basename(src))[0]
    obj = os.path.join(outdir, stem + ".obj")
    cod = os.path.join(outdir, stem + ".cod")
    cmd = [CL] + BASE + [gflag, "/Fo" + obj, "/Fa" + cod, src]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return r, cod

def parse_cod(cod):
    procs = []
    cur = None
    for line in open(cod, errors="ignore"):
        m = re.match(r"^(\?\S+|_\S+)\s+PROC\b", line)
        if m:
            cur = {"sym": m.group(1), "ins": []}
            procs.append(cur)
            continue
        parts = line.rstrip("\n").split("\t")
        if cur is not None and len(parts) >= 3 and re.match(r"^\s*[0-9a-f]{5}$", parts[0]):
            cur["ins"].append(" ".join(p.strip() for p in parts[2:] if p.strip()))
        elif cur is not None and len(parts) >= 3 and parts[0].strip() == "" and cur["ins"]:
            # wrapped continuation of previous instruction's bytes
            cur["ins"][-1] += " " + " ".join(p.strip() for p in parts[1:] if p.strip())
    return procs

def main():
    patterns = sys.argv[1:] or ["t_*.cpp"]
    files = []
    for p in patterns:
        files += sorted(glob.glob(os.path.join(ROOT, p)))
    out = []
    for src in files:
        stem = os.path.splitext(os.path.basename(src))[0]
        for g in ("/G6", "/G7"):
            outdir = os.path.join(ROOT, "out_g6" if g == "/G6" else "out_g7")
            r, cod = compile_one(src, g, outdir)
            out.append(f"=== {stem} {g} rc={r.returncode}")
            if r.returncode != 0:
                out.append((r.stdout + r.stderr)[-800:])
                continue
            for pr in parse_cod(cod):
                sym = pr["sym"]
                ins = pr["ins"]
                # print last 10 instructions per proc (all if short)
                out.append(f"-- {sym} ({len(ins)} ins)")
                for i in ins[-10:]:
                    out.append(f"   {i}")
    txt = "\n".join(out)
    print(txt)
    open(os.path.join(ROOT, "results.txt"), "w").write(txt)

if __name__ == "__main__":
    main()
