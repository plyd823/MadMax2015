# Matching workflow

One function per pass.

1. Build: `docker exec mm ninja`
2. Pick: `docker exec mm python3 tools/progress.py`
   Start with the highest score that is not 100%.
3. Diff that function in objdiff.
4. Change the source (or the header, if member offsets differ). Rebuild.
5. When objdiff agrees, including call targets and data references, commit.

## Reading a diff

| Symptom | Likely cause |
|---|---|
| Same instructions, different `[reg+0x..]` | Wrong class layout: check the DWARF dump |
| One extra load before a member access | Member declared as pointer, or an extra `->` |
| Missing `call` | Function inlined differently, or a missing statement |
| Stub | Body not written yet |

## Order of work

1. Near matches (cheap, and they expose header errors).
2. Small stubs in a class whose layout is already confirmed.
3. Large stubs.

Fix a class layout before writing more of its functions.

## Cross-reference (GOG Windows build)

Use it for control flow only. Class offsets differ from Linux; ADF data
structs match.
