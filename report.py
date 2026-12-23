"""Reproduce the comparison from numeric grades. No model access or C execution."""
import argparse
from collections import defaultdict
from pathlib import Path
import random
from statistics import mean
import json
from bench import verify, read, perfect, COMPONENTS, ROOT

SOL = "GPT-6.2 Sol"
OPUS = "Claude Opus 5.6"
GEMINI = "Gemini 4 Neon"
WEIGHTS = dict(zip(COMPONENTS, (.30, .25, .15, .15, .15)))


def groups(rows, tasks):
    data = defaultdict(lambda: defaultdict(list))
    for row in rows:
        key, rep = row["task"], row["rep"]
        if key not in tasks or rep not in (0, 1, 2):
            raise ValueError((key, rep))
        if not all(0 <= row[k] <= 1 for k in ("L5", *COMPONENTS)):
            raise ValueError("Out-of-range score")
        if abs(sum(row[k]*w for k, w in WEIGHTS.items()) - row["L5"]) > .000002:
            raise ValueError("Inconsistent L5")
        data[row["model"]][key].append(row)
    for name, model in data.items():
        if set(tasks) != set(model) or any(sorted(r["rep"] for r in a) != [0,1,2] for a in model.values()):
            raise ValueError(f"{name} needs exactly three attempts for each of 100 prompts")
    return data


def by_task(model, metric="L5"):
    return {k: mean(r[metric] for r in rows) for k, rows in model.items()}


def tracks(name, values):
    ida = [v for k,v in values.items() if k.endswith("/ida")]
    ghidra = [v for k,v in values.items() if k.endswith("/ghidra")]
    deltas = [v-values[k[:-3]+"ghidra"] for k,v in values.items() if k.endswith("/ida")]
    print(f"{name:20} IDA {mean(ida):.2%}   Ghidra {mean(ghidra):.2%}   "
          f"IDA higher {sum(d>0 for d in deltas)}/50   mean absolute gap {100*mean(map(abs,deltas)):.2f} pts")


def paired(left, right):
    a, b = by_task(left), by_task(right)
    diffs = {k: 100*(a[k]-b[k]) for k in a}
    means = program_means(diffs)
    rng = random.Random(1)
    draws = sorted(mean(rng.choices(list(means.values()), k=len(means))) for _ in range(5000))
    separated = sum(min(r["L5"] for r in left[k]) > max(r["L5"] for r in right[k]) for k in left)
    print(f"Lead {mean(diffs.values()):+.2f} pts, program bootstrap [{draws[125]:+.2f}, {draws[4874]:+.2f}], "
          f"higher means {sum(d>0 for d in diffs.values())}/100, all repeats higher {separated}/100")
    for metric, weight in WEIGHTS.items():
        x, y = by_task(left, metric), by_task(right, metric)
        gap = 100*(mean(x.values()) - mean(y.values()))
        print(f"{metric:10} {mean(x.values()):.2%} vs {mean(y.values()):.2%}, "
              f"{gap:+.2f} pts, weighted {gap*weight:+.2f}, higher {sum(x[k]>y[k] for k in x)}/100")
    for i in range(5):
        print(f"B{i} {mean(v for k,v in diffs.items() if k.split('/')[1]=='B'+str(i)):+.2f} pts")


def program_means(values):
    programs = sorted({k.split("/")[0] for k in values})
    return {p: mean(v for k,v in values.items() if k.startswith(p+"/")) for p in programs}


def figure(data):
    a, b, c = (program_means(by_task(data[m])) for m in (SOL, OPUS, GEMINI))
    labels = ["Calibration", "Wire format", "Virtual machine", "Toy cipher", "Object system",
              "Exceptions", "Scheduler", "Garbage collector", "Signal processing", "Compression"]
    svg = ['<svg xmlns="http://www.w3.org/2000/svg" width="960" height="630" viewBox="0 0 960 630" role="img" aria-labelledby="title desc">',
           '<title id="title">Structural similarity by program</title>',
           '<desc id="desc">Mean structural similarity across five builds, two decompilers and three attempts. Gemini leads on the object system, garbage collector and signal processing. Opus leads on the other seven programs.</desc>',
           '<rect width="960" height="630" fill="#faf9f5"/>',
           '<g font-family="Segoe UI, Arial, sans-serif" fill="#172b37">']
    def label(x,y,t,size=17,color="#172b37",anchor="start",weight=400):
        svg.append(f'<text x="{x}" y="{y}" fill="{color}" font-size="{size}" text-anchor="{anchor}" font-weight="{weight}">{t}</text>')
    def x(v):
        return round(221 + (100*v-50)*11.5, 1)
    blue, red, green = "#075d8a", "#a33a12", "#006d53"
    label(32,45,"How closely did each model recover the original C?",28,weight=650)
    label(32,78,"Mean structural similarity across 30 reconstructions per program and model",17,"#516474")
    label(32,119,"PROGRAM",14,weight=700)
    label(760,119,"SOL",14,blue,"end",700)
    label(850,119,"GEMINI",14,green,"end",700)
    label(928,119,"OPUS",14,red,"end",700)
    for tick in range(50,91,10):
        pos=x(tick/100)
        label(pos,119,f"{tick}%",14,"#516474","middle")
        svg.append(f'<path d="M{pos} 134V560" stroke="#d8deda"/>')
    for i,p in enumerate(sorted(a)):
        y=156+i*42
        label(32,y+6,labels[int(p[1:3])])
        svg.append(f'<path d="M{x(min(a[p],b[p],c[p]))} {y}H{x(max(a[p],b[p],c[p]))}" stroke="#a7b6b8" stroke-width="3"/>')
        svg.append(f'<circle cx="{x(a[p])}" cy="{y}" r="6" fill="{blue}"/>')
        svg.append(f'<rect x="{x(b[p])-5.5}" y="{y-5.5}" width="11" height="11" fill="{red}"/>')
        svg.append(f'<path d="M{x(c[p])} {y-7}l7 7 -7 7 -7 -7Z" fill="{green}"/>')
        for pos,values,color in [(760,a,blue),(850,c,green),(928,b,red)]:
            label(pos,y+6,f"{100*values[p]:.1f}",17,color,"end",600)
    label(32,599,"DecompBench v2     /     Circles show GPT-6.2 Sol. Diamonds show Gemini 4 Neon. Squares show Claude Opus 5.6.",15,"#516474")
    svg.append("</g></svg>")
    path = ROOT / "figures/programs.svg"
    path.parent.mkdir(exist_ok=True)
    path.write_bytes(("\n".join(svg)+"\n").encode())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--add", type=Path, help="A complete score file with a new model label")
    parser.add_argument("--figure", action="store_true", help="Regenerate the per-program chart")
    args = parser.parse_args()
    tasks = verify()
    rows = read("results/attempts.json")
    if args.add:
        extra = json.loads(args.add.read_bytes())
        if len(extra) != 300 or len({r["model"] for r in extra}) != 1:
            parser.error("Expected a complete 300-attempt run for one additional model")
        rows += extra
    data = groups(rows, tasks)
    raw = {k:v["L5"] for k,v in read("results/baselines.json").items()}
    tracks("Application only", raw)
    for name, model in data.items():
        attempts = [r for a in model.values() for r in a]
        tracks(name, by_task(model))
        observed = [r["behavior"] for r in attempts if r["behavior"] is not None]
        behavior = (f"perfect behavior {sum(map(perfect,observed))}/{len(observed)}"
                    if observed else "behavior unreported")
        print(f"Mean structural similarity {mean(by_task(model).values()):.2%}, "
              f"below baseline {sum(r['L5']<raw[r['task']] for r in attempts)}/300, {behavior}")
        if name != SOL:
            print(name, "minus", SOL)
            paired(model, data[SOL])
    print(OPUS, "minus", GEMINI)
    paired(data[OPUS], data[GEMINI])
    if args.figure:
        figure(data)


if __name__ == "__main__":
    main()
