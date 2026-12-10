#!/usr/bin/python3
"""
Live speed control for the APJ6 Carrera car, with a web page.

Run:    python apj6_live_control.py
Then open http://localhost:8000 in your browser (it opens automatically).

- Talks to the car on UDP port 2390, exactly like apj6_execute_testcase.py,
  so do not run both at the same time.
- Sends the current target back to the car after every packet it receives
  (like --echo), so the car's 2 s command timeout never triggers.
- Logs every packet to logs/live_XX.csv in the same format as the test logs.
- Can run a test case (a CSV in the same format as control.csv) from the page,
  or straight away with:  python apj6_live_control.py --test control.csv
  Every packet during the test is also saved to logs/test_<name>_XX.csv.
- Test steps can also be typed in on the page ("speed X for Y seconds"),
  run straight away, and saved as a test file in the tests/ folder.
- The Logs tab shows any CSV from the logs/ folder as a chart (zoom, pan,
  read values under the mouse, car restarts marked).
- Safety: if the web page stops talking to this program for STALE_PAGE_S
  seconds (tab closed, laptop asleep), the target is set to 0.
  Ctrl+C also sends a stop before exiting.
"""

import argparse
import csv
import glob
import json
import math
import os
import socket
import struct
import threading
import time
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

UDP_PORT = 2390
HTTP_PORT = 8000
SPEED_SCALE = 1         # set_speed is sent as real speed (the model no longer has the x10 Gain)
MAX_TARGET = 1300       # highest target the slider allows (car tops out around here)
STALE_PAGE_S = 2.0      # stop the car if the page is silent this long
HISTORY_S = 20          # seconds of data kept for the chart
PACKET_FMT = "<IIfffffffI"
TEST_DIR = "tests"      # where test files typed in on the page are saved
MAX_STEP_S = 600        # longest allowed single step

lock = threading.Lock()
state = {
    "target": 0.0,            # target speed in real speed units
    "last_page": time.time(),
    "cars": [],
    "last_rx": 0.0,
    "latest": None,
    "history": [],            # [t, target, speed, power, car_target]
    "log_name": "",
    "set_distance": 0.0,      # sent to the car (0 = ACC uses its own gap)
    "inputs": [0.0] * 5,      # spare inputs a..e sent to the car
    "test": None,             # info about the running / last test case
    "test_log": None,         # open file of the running test
}
test_stop = threading.Event()
started_at = time.time()
packet_counter = 0


LOG_DIR = "logs"


def pick_log_name(base="live"):
    os.makedirs(LOG_DIR, exist_ok=True)
    for i in range(100):
        name = os.path.join(LOG_DIR, f"{base}_{i:02}.csv")
        if not os.path.exists(name):
            return name
    return os.path.join(LOG_DIR, f"{base}_99.csv")


def pack_command(target, set_distance=0.0, inputs=(0.0, 0.0, 0.0, 0.0, 0.0)):
    global packet_counter
    packet_counter += 1
    millis = int((time.time() - started_at) * 1000)
    return struct.pack(PACKET_FMT, 2, packet_counter,
                       target / SPEED_SCALE, set_distance,  # set_speed, set_distance (0 = ACC uses its own gap)
                       *[float(x) for x in inputs],         # a..e
                       millis)


LOG_HEADER = ("car_id,millis,set_speed,set_distance,in_a,in_b,in_c,in_d,in_e,"
              "speed,distance,out_a,out_b,out_c,out_d,out_e")


# ---------------------------------------------------------------- log viewer

def list_logs():
    """All CSV files in the logs folder, newest first."""
    out = []
    if os.path.isdir(LOG_DIR):
        for name in os.listdir(LOG_DIR):
            path = os.path.join(LOG_DIR, name)
            if name.lower().endswith(".csv") and os.path.isfile(path):
                st = os.stat(path)
                out.append({"name": name, "size": st.st_size, "mtime": st.st_mtime})
    out.sort(key=lambda f: f["mtime"], reverse=True)
    return out


def read_log(name):
    """Read one log file for the chart.

    Time axis: the car's millis, so gaps show up. When millis jumps back
    (the car restarted) or makes a big jump, the step counts as 50 ms and the
    time is saved in 'restarts' so the page can mark it.
    """
    if name not in {f["name"] for f in list_logs()}:
        raise ValueError("unknown log file")
    with open(os.path.join(LOG_DIR, name), newline="") as f:
        rows = list(csv.reader(f))
    if not rows:
        raise ValueError("empty file")
    header = [h.strip() for h in rows[0]]
    data = {h: [] for h in header}
    t, restarts = [], []
    t_now, last_ms = 0.0, None
    ms_col = header.index("millis") if "millis" in header else None
    for row in rows[1:]:
        if len(row) < len(header) or not any(c.strip() for c in row):
            continue                       # half-written last line or empty line
        if ms_col is not None:
            try:
                ms = float(row[ms_col])
            except ValueError:
                ms = None
            if last_ms is not None and ms is not None:
                step = ms - last_ms
                if step < 0:
                    restarts.append(round(t_now + 0.05, 3))
                if 0 <= step < 2000:
                    t_now += step / 1000.0
                else:
                    t_now += 0.05
            elif last_ms is not None:
                t_now += 0.05
            last_ms = ms if ms is not None else last_ms
        elif t:
            t_now += 0.05
        t.append(round(t_now, 3))
        for h, c in zip(header, row):
            try:
                v = float(c)
                data[h].append(round(v, 2) if math.isfinite(v) else None)
            except ValueError:
                data[h].append(None)
    numeric = [h for h in header if any(v is not None for v in data[h])]
    return {"ok": True, "name": name, "rows": len(t), "t": t, "restarts": restarts,
            "columns": numeric, "data": {h: data[h] for h in numeric}}


# ---------------------------------------------------------------- test cases
def list_tests():
    """CSV files in the project folder (and an optional tests/ folder) that look like test cases."""
    found = []
    for path in sorted(glob.glob("*.csv") + glob.glob(os.path.join("tests", "*.csv"))):
        try:
            with open(path, newline="") as f:
                header = f.readline().lower()
            if "delay" in header and "set_speed" in header:
                found.append(path.replace(os.sep, "/"))
        except OSError:
            pass
    return found


def read_test(path):
    """Rows of (duration s, set_speed, set_distance, [a..e]). Blank lines are skipped."""
    steps = []
    with open(path, newline="") as f:
        reader = csv.reader(f)
        next(reader, None)                       # header
        for n, row in enumerate(reader, start=2):
            values = [x.strip() for x in row if x.strip() != ""]
            if not values:
                continue
            try:
                nums = [float(x) for x in values]
            except ValueError:
                raise ValueError(f"{path}, line {n}: not a number: {row}")
            if len(nums) < 2:
                raise ValueError(f"{path}, line {n}: needs at least delay and set_speed")
            nums += [0.0] * (8 - len(nums))
            steps.append((nums[0] / 1000.0, nums[1], nums[2], nums[3:8]))
    if not steps:
        raise ValueError(f"{path} has no test steps")
    return steps


def set_command(target, set_distance=0.0, inputs=(0.0,) * 5):
    with lock:
        state["target"] = max(0.0, min(float(MAX_TARGET), float(target)))
        state["set_distance"] = float(set_distance)
        state["inputs"] = [float(x) for x in inputs]


def close_test_log(status):
    with lock:
        if state["test_log"] is not None:
            state["test_log"].close()
            state["test_log"] = None
        if state["test"] is not None:
            state["test"]["status"] = status
            state["test"]["running"] = False


def safe_name(name):
    keep = "".join(ch if ch.isalnum() or ch in "-_" else "_" for ch in str(name).strip())
    return keep[:40] or "manual"


def steps_from_json(raw):
    """Steps typed in on the page: [{duration, speed, distance}] -> runner format."""
    steps = []
    for n, st in enumerate(raw, start=1):
        try:
            dur = float(st["duration"])
            speed = float(st["speed"])
            dist = float(st.get("distance") or 0)
        except (KeyError, TypeError, ValueError):
            raise ValueError(f"step {n}: duration and speed must be numbers")
        if not 0.05 <= dur <= MAX_STEP_S:
            raise ValueError(f"step {n}: duration must be between 0.05 and {MAX_STEP_S} s")
        if not 0 <= speed <= MAX_TARGET:
            raise ValueError(f"step {n}: speed must be between 0 and {MAX_TARGET}")
        if not 0 <= dist <= 1500:
            raise ValueError(f"step {n}: gap must be between 0 and 1500")
        steps.append((dur, speed, dist, [0.0] * 5))
    if not steps:
        raise ValueError("add at least one step")
    return steps


def save_test(name, steps):
    os.makedirs(TEST_DIR, exist_ok=True)
    path = os.path.join(TEST_DIR, safe_name(name) + ".csv")
    with open(path, "w", newline="") as f:
        f.write("delay, set_speed, set_distance, a, b, c, d, e\n")
        for dur, speed, dist, inputs in steps:
            f.write(f"{round(dur * 1000)}, {speed:g}, {dist:g}, " + ", ".join(f"{x:g}" for x in inputs) + "\n")
    return path.replace(os.sep, "/")


def run_test(path, steps=None, name=None):
    """Runs in its own thread: plays the test step by step and logs it to its own file.
    Either `path` (a test CSV) or `steps` + `name` (typed in on the page)."""
    if steps is None:
        try:
            steps = read_test(path)
        except (OSError, ValueError) as err:
            with lock:
                state["test"] = {"file": path, "running": False, "status": f"error: {err}"}
            print(f"Test not started: {err}")
            return
        stem = os.path.splitext(os.path.basename(path))[0]
    else:
        stem = safe_name(name)
        path = f"{stem} (typed in)"
    total = sum(s[0] for s in steps)
    log_name = pick_log_name(f"test_{stem}")
    with lock:
        state["test"] = {"file": path, "running": True, "status": "waiting for car",
                         "step": 0, "steps": len(steps), "elapsed": 0.0, "total": total,
                         "log_name": log_name, "set_speed": 0.0}

    # wait (max 30 s) until a car is sending
    t0 = time.time()
    while time.time() - state["last_rx"] > 0.5:
        if test_stop.is_set() or time.time() - t0 > 30:
            close_test_log("stopped" if test_stop.is_set() else "no car found within 30 s")
            return
        time.sleep(0.1)

    with lock:
        f = open(log_name, "w", newline="", buffering=1)   # line-buffered: survives a crash
        f.write(LOG_HEADER + ",test_time,test_step\n")
        state["test_log"] = f
        state["test"].update(status="running", started=time.time())
    print(f"Test {path} started ({len(steps)} steps, {total:.1f} s), saving to {log_name}")

    start = time.time()
    end_of_step = start
    for i, (dur, speed, dist, inputs) in enumerate(steps, start=1):
        set_command(speed, dist, inputs)
        with lock:
            state["test"].update(step=i, set_speed=speed)
        end_of_step += dur
        while time.time() < end_of_step:
            if test_stop.is_set():
                # whoever stopped the test (Stop button, Space, slider, page closed) set the new target
                time.sleep(1.0)                 # log the car slowing down
                close_test_log("stopped")
                print("Test stopped")
                return
            with lock:
                state["test"]["elapsed"] = time.time() - start
            time.sleep(0.02)

    set_command(0.0)                            # make sure the car stops at the end
    time.sleep(1.0)
    with lock:
        state["test"]["elapsed"] = total
    close_test_log("finished")
    print(f"Test finished, saved to {log_name}")


def start_test(path=None, steps=None, name=None):
    with lock:
        if state["test"] and state["test"].get("running"):
            return False, "a test is already running"
    if steps is None and not os.path.isfile(path):
        return False, f"file not found: {path}"
    test_stop.clear()
    threading.Thread(target=run_test, args=(path, steps, name), daemon=True).start()
    return True, "started"


def stop_test():
    with lock:
        running = bool(state["test"] and state["test"].get("running"))
    if running:
        test_stop.set()
    return running


def udp_loop(sock, log_name):
    with open(log_name, "w", newline="") as f:
        f.write(LOG_HEADER + "\n")
    while True:
        try:
            message, address = sock.recvfrom(1024)
        except (socket.timeout, TimeoutError):
            continue
        except OSError:
            return  # socket closed on exit
        try:
            car_id, count, speed, distance, a, b, c, d, e, millis = struct.unpack(PACKET_FMT, message)
        except struct.error:
            continue

        now = time.time()
        with lock:
            if now - state["last_page"] > STALE_PAGE_S and (state["target"] != 0 or any(state["inputs"])):
                print("Web page went quiet: target and inputs a..e set to 0")
                state["target"] = 0.0
                state["inputs"] = [0.0] * 5      # a..e too: a test may drive the car through input a
                if state["test"] and state["test"].get("running"):
                    test_stop.set()
            target = state["target"]
            set_distance = state["set_distance"]
            inputs = list(state["inputs"])
            test_log = state["test_log"]
            test_info = state["test"]
            if address not in state["cars"]:
                state["cars"].append(address)
                print(f"Car connected from {address}")
            state["last_rx"] = now
            state["latest"] = {
                "car_id": car_id, "speed": speed, "distance": distance,
                "power": d, "car_target": b * SPEED_SCALE, "battery": e,
            }
            t = round(now - started_at, 2)
            state["history"].append([t, target, round(speed), round(d, 1), b * SPEED_SCALE])
            cutoff = t - HISTORY_S
            while state["history"] and state["history"][0][0] < cutoff:
                state["history"].pop(0)

        # reply with the current target (keeps the car's timeout fed, one packet per packet)
        sock.sendto(pack_command(target, set_distance, inputs), address)

        line = (f"{car_id},{millis},{target / SPEED_SCALE},{set_distance},"
                + ",".join(f"{x:g}" for x in inputs)
                + f",{speed},{distance},{a},{b},{c},{d},{e}")
        with open(log_name, "a", newline="") as f:
            f.write(line + "\n")
        if test_log is not None:
            with lock:
                if state["test_log"] is test_log and not test_log.closed:
                    test_t = now - test_info.get("started", now)
                    test_log.write(f"{line},{test_t:.3f},{test_info.get('step', 0)}\n")


PAGE = r"""<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>APJ6 live speed control</title>
<style>
  :root { --bg:#f7f6f2; --card:#fff; --text:#22221f; --muted:#6b6a64; --line:#e2e0d8;
          --target:#7f77dd; --speed:#1d9e75; --power:#d85a30; --stop:#c0392b; }
  @media (prefers-color-scheme: dark) {
    :root { --bg:#1d1d1b; --card:#262624; --text:#ecebe6; --muted:#a3a19a; --line:#3a3936; } }
  * { box-sizing:border-box; }
  body { margin:0; font-family:system-ui,-apple-system,"Segoe UI",sans-serif; background:var(--bg); color:var(--text); }
  main { max-width:900px; margin:0 auto; padding:24px 16px 40px; }
  h1 { font-size:20px; font-weight:500; margin:0 0 4px; }
  .sub { color:var(--muted); font-size:14px; margin-bottom:20px; }
  .card { background:var(--card); border:1px solid var(--line); border-radius:12px; padding:20px; margin-bottom:16px; }
  .row { display:flex; align-items:center; gap:16px; flex-wrap:wrap; }
  .big { font-size:40px; font-weight:500; font-variant-numeric:tabular-nums; min-width:120px; }
  input[type=range] { flex:1; min-width:220px; height:32px; accent-color:var(--target); }
  button { font:inherit; font-size:15px; padding:9px 14px; border-radius:8px; border:1px solid var(--line);
           background:var(--card); color:var(--text); cursor:pointer; }
  button:hover { border-color:var(--muted); }
  #stop { background:var(--stop); border-color:var(--stop); color:#fff; font-weight:500; padding:12px 28px; }
  .presets { margin-top:14px; gap:8px; }
  .stats { display:grid; grid-template-columns:repeat(auto-fit,minmax(130px,1fr)); gap:12px; }
  .stat .label { font-size:13px; color:var(--muted); }
  .stat .val { font-size:24px; font-weight:500; font-variant-numeric:tabular-nums; }
  .dot { display:inline-block; width:10px; height:10px; border-radius:50%; background:#999; margin-right:6px; }
  .ok { background:var(--speed); } .bad { background:var(--stop); }
  canvas { width:100%; height:280px; display:block; }
  .legend { display:flex; gap:18px; font-size:13px; color:var(--muted); margin-top:8px; }
  .legend span::before { content:""; display:inline-block; width:14px; height:3px; margin-right:6px; vertical-align:middle; background:var(--c); }
  .hint { font-size:13px; color:var(--muted); margin-top:10px; }
  .inp { font:inherit; padding:8px; border-radius:8px; border:1px solid var(--line); background:var(--card); color:var(--text); }
  table { width:100%; border-collapse:collapse; margin-top:16px; font-size:15px; }
  th { text-align:left; font-weight:500; font-size:13px; color:var(--muted); padding:4px 6px; }
  td { padding:4px 6px; border-top:1px solid var(--line); }
  td input { width:100%; max-width:140px; font:inherit; padding:6px 8px; border-radius:6px; border:1px solid var(--line); background:var(--card); color:var(--text); font-variant-numeric:tabular-nums; }
  tr.current td { background:color-mix(in srgb, var(--target) 14%, transparent); }
  button.primary { background:var(--target); border-color:var(--target); color:#fff; }
  .x { padding:4px 10px; }
  .tabs { display:flex; gap:4px; margin-bottom:16px; border-bottom:1px solid var(--line); }
  .tabs button { border:none; border-bottom:2px solid transparent; border-radius:0; background:none; padding:8px 14px; color:var(--muted); }
  .tabs button.on { color:var(--text); border-bottom-color:var(--target); }
  #lchart1 { height:320px; } #lchart2 { height:200px; }
  .lcanvas { cursor:crosshair; touch-action:none; }
  .cols { display:grid; grid-template-columns:repeat(auto-fill,minmax(230px,1fr)); gap:6px 14px; margin-top:14px; font-size:14px; }
  .cols label { display:flex; align-items:center; gap:8px; }
  .cols .sw { width:12px; height:12px; border-radius:3px; flex:none; }
  .cols select { font:inherit; font-size:13px; padding:3px 4px; border-radius:6px; border:1px solid var(--line); background:var(--card); color:var(--text); }
  .cols .nm { flex:1; overflow:hidden; text-overflow:ellipsis; white-space:nowrap; }
  #readout { font-size:13px; color:var(--muted); min-height:20px; margin-top:8px; font-variant-numeric:tabular-nums; }
  #readout b { font-weight:500; color:var(--text); }
</style></head><body><main>
  <h1>APJ6 live speed control</h1>
  <div class="sub"><span id="dot" class="dot"></span><span id="conn">Waiting for car…</span> · logging to <span id="log"></span></div>

  <div class="tabs" role="tablist">
    <button id="tabbtn-live" class="on" role="tab">Live</button>
    <button id="tabbtn-logs" role="tab">Logs</button>
  </div>

  <div id="tab-live">
  <div class="card">
    <div class="row">
      <div class="big" id="tval">0</div>
      <input id="slider" type="range" min="0" max="__MAX__" step="10" value="0" aria-label="Target speed">
      <button id="stop">Stop</button>
    </div>
    <div class="row presets">
      <button data-v="900">900</button><button data-v="1000">1000</button>
      <button data-v="1100">1100</button><button data-v="1200">1200</button>
    </div>
    <div class="hint">Arrow keys change the target by 10, Space stops the car. Closing this page also stops the car. Using the slider or buttons during a test stops the test.</div>
  </div>

  <div class="card">
    <div class="row">
      <strong style="font-weight:500">Test case</strong>
      <select id="testfile" class="inp"></select>
      <button id="teststart">Run file</button>
      <button id="testload">Edit file</button>
      <button id="teststop">Stop test</button>
    </div>

    <table id="steps">
      <thead><tr><th>#</th><th>Speed</th><th>For (s)</th><th>Gap (0 = ACC default)</th><th></th></tr></thead>
      <tbody></tbody>
    </table>
    <div class="row" style="gap:8px;margin-top:10px">
      <button id="addstep">+ Add step</button>
      <button id="runsteps" class="primary">Run these steps</button>
      <span style="flex:1"></span>
      <input id="testname" class="inp" value="manual" aria-label="Test name" style="width:160px">
      <button id="savesteps">Save as file</button>
    </div>
    <div class="hint" id="stepsum"></div>
    <div style="height:6px;background:var(--line);border-radius:3px;margin-top:14px;overflow:hidden">
      <div id="testbar" style="height:6px;width:0;background:var(--target)"></div>
    </div>
    <div class="hint" id="teststatus">No test running. Test files use the control.csv format (delay in ms, set_speed, set_distance, a..e).</div>
  </div>

  <div class="card stats">
    <div class="stat"><div class="label">Measured speed</div><div class="val" id="s_speed">–</div></div>
    <div class="stat"><div class="label">Target the car has</div><div class="val" id="s_ct">–</div></div>
    <div class="stat"><div class="label">Motor power (out_d)</div><div class="val" id="s_pow">–</div></div>
    <div class="stat"><div class="label">Distance</div><div class="val" id="s_dist">–</div></div>
    <div class="stat"><div class="label">Battery</div><div class="val" id="s_bat">–</div></div>
  </div>

  <div class="card">
    <canvas id="chart"></canvas>
    <div class="legend">
      <span style="--c:var(--target)">Target speed</span>
      <span style="--c:var(--speed)">Measured speed</span>
      <span style="--c:var(--power)">Power ×10</span>
    </div>
  </div>
  </div>

  <div id="tab-logs" hidden>
    <div class="card">
      <div class="row" style="gap:8px">
        <select id="logfile" class="inp" style="flex:1;min-width:220px" aria-label="Log file"></select>
        <button id="logopen" class="primary">Open</button>
        <button id="logrefresh">Refresh list</button>
      </div>
      <div class="hint" id="loginfo">Pick a log file from the logs folder. The newest is at the top.</div>
      <div class="cols" id="logcols"></div>
      <div class="hint">For each column choose the top chart, the bottom chart or off. out_a–out_e are named the way the current Simulink model uses them; older logs may have used them for something else.</div>
    </div>
    <div class="card">
      <div class="row" style="gap:8px;margin-bottom:10px">
        <button id="zoomin">Zoom in</button><button id="zoomout">Zoom out</button>
        <button id="panleft" aria-label="Move left">◀</button><button id="panright" aria-label="Move right">▶</button>
        <button id="zoomreset">Whole log</button>
        <span class="hint" style="margin:0">Drag across a chart to zoom in, scroll to zoom, double-click for the whole log. Red dashed lines are car restarts.</span>
      </div>
      <canvas id="lchart1" class="lcanvas"></canvas>
      <canvas id="lchart2" class="lcanvas" style="margin-top:10px"></canvas>
      <div id="readout"></div>
    </div>
  </div>
</main>
<script>
const slider = document.getElementById('slider');
const tval = document.getElementById('tval');
let sendTimer = null;

function setTarget(v, immediate) {
  v = Math.max(0, Math.min(__MAX__, Math.round(v / 10) * 10));
  slider.value = v; tval.textContent = v;
  clearTimeout(sendTimer);
  const send = () => fetch('/set', {method:'POST', headers:{'Content-Type':'application/json'},
                                    body: JSON.stringify({target: v})}).catch(()=>{});
  if (immediate) send(); else sendTimer = setTimeout(send, 60);
}
slider.addEventListener('input', () => setTarget(+slider.value));
document.getElementById('stop').addEventListener('click', () => setTarget(0, true));
document.querySelectorAll('[data-v]').forEach(b => b.addEventListener('click', () => setTarget(+b.dataset.v, true)));
document.addEventListener('keydown', e => {
  const tag = e.target.tagName;
  if ((tag === 'INPUT' && e.target.type !== 'range') || tag === 'SELECT' || tag === 'TEXTAREA') return;  // typing in a field
  if (e.code === 'Space') { e.preventDefault(); setTarget(0, true); }
  else if (document.getElementById('tab-live').hidden) return;
  else if (e.key === 'ArrowRight' || e.key === 'ArrowUp') { e.preventDefault(); setTarget(+slider.value + 10); }
  else if (e.key === 'ArrowLeft' || e.key === 'ArrowDown') { e.preventDefault(); setTarget(+slider.value - 10); }
});

const canvas = document.getElementById('chart');
const ctx = canvas.getContext('2d');
function css(v) { return getComputedStyle(document.documentElement).getPropertyValue(v).trim(); }

function draw(hist) {
  const dpr = window.devicePixelRatio || 1;
  const W = canvas.clientWidth, H = canvas.clientHeight;
  canvas.width = W * dpr; canvas.height = H * dpr; ctx.setTransform(dpr,0,0,dpr,0,0);
  ctx.clearRect(0,0,W,H);
  const L = 44, R = 8, T = 8, B = 22, yMax = 1600, span = __HIST__;
  const tEnd = hist.length ? hist[hist.length-1][0] : span, tStart = tEnd - span;
  const x = t => L + (t - tStart) / span * (W - L - R);
  const y = v => T + (1 - Math.min(v, yMax) / yMax) * (H - T - B);
  ctx.strokeStyle = css('--line'); ctx.fillStyle = css('--muted'); ctx.font = '11px system-ui'; ctx.lineWidth = 1;
  for (let v = 0; v <= yMax; v += 400) {
    ctx.beginPath(); ctx.moveTo(L, y(v)); ctx.lineTo(W - R, y(v)); ctx.stroke();
    ctx.fillText(v, 6, y(v) + 4);
  }
  for (let s = Math.ceil(tStart / 5) * 5; s <= tEnd; s += 5) ctx.fillText(s + 's', x(s) - 8, H - 6);
  const line = (idx, color, scale, width) => {
    ctx.strokeStyle = color; ctx.lineWidth = width; ctx.beginPath();
    hist.forEach((p, i) => { const px = x(p[0]), py = y(p[idx] * scale); i ? ctx.lineTo(px, py) : ctx.moveTo(px, py); });
    ctx.stroke();
  };
  line(3, css('--power'), 10, 1.2);
  line(2, css('--speed'), 1, 1.6);
  line(1, css('--target'), 1, 2.2);
}

const sel = document.getElementById('testfile');
async function loadTests() {
  try {
    const files = await (await fetch('/tests')).json();
    sel.innerHTML = files.length ? files.map(f => `<option>${f}</option>`).join('') : '<option value="">no test CSVs found</option>';
  } catch (e) {}
}
document.getElementById('teststart').addEventListener('click', async () => {
  if (!sel.value) return;
  const r = await fetch('/test/start', {method:'POST', headers:{'Content-Type':'application/json'}, body: JSON.stringify({file: sel.value})});
  const j = await r.json();
  if (!j.ok) document.getElementById('stepsum').textContent = 'Not started: ' + j.message;
});
document.getElementById('teststop').addEventListener('click', () => fetch('/test/stop', {method:'POST'}));
loadTests();

// ---- step editor
const tbody = document.querySelector('#steps tbody');
function stepRow(st) {
  const tr = document.createElement('tr');
  tr.innerHTML = `<td class="n"></td>
    <td><input type="number" class="sp" min="0" max="__MAX__" step="10" value="${st.speed}"></td>
    <td><input type="number" class="du" min="0.05" step="0.5" value="${st.duration}"></td>
    <td><input type="number" class="di" min="0" max="1500" step="10" value="${st.distance || 0}"></td>
    <td><button class="x" title="Remove step" aria-label="Remove step">✕</button></td>`;
  tr.querySelector('.x').addEventListener('click', () => { tr.remove(); renumber(); });
  tr.querySelectorAll('input').forEach(i => i.addEventListener('input', renumber));
  tbody.appendChild(tr);
}
function readSteps() {
  return [...tbody.querySelectorAll('tr')].map(tr => ({
    speed: parseFloat(tr.querySelector('.sp').value),
    duration: parseFloat(tr.querySelector('.du').value),
    distance: parseFloat(tr.querySelector('.di').value) || 0 }));
}
function renumber() {
  [...tbody.querySelectorAll('tr')].forEach((tr, i) => tr.querySelector('.n').textContent = i + 1);
  const st = readSteps(), total = st.reduce((a, s) => a + (isFinite(s.duration) ? s.duration : 0), 0);
  document.getElementById('stepsum').textContent = st.length
    ? `${st.length} steps, ${total.toFixed(1)} s in total. The car stops automatically at the end.`
    : 'No steps yet.';
}
function setSteps(list) { tbody.innerHTML = ''; list.forEach(stepRow); renumber(); }
setSteps([{speed: 900, duration: 3}, {speed: 1100, duration: 3}, {speed: 0, duration: 2}]);
document.getElementById('addstep').addEventListener('click', () => {
  const st = readSteps(), last = st[st.length - 1];
  stepRow({speed: last ? last.speed : 900, duration: last ? last.duration : 3, distance: last ? last.distance : 0});
  renumber();
});
async function postSteps(url) {
  const r = await fetch(url, {method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({steps: readSteps(), name: document.getElementById('testname').value})});
  return r.json();
}
let editorRunning = false;
document.getElementById('runsteps').addEventListener('click', async () => {
  const j = await postSteps('/test/run_steps');
  if (!j.ok) document.getElementById('stepsum').textContent = 'Not started: ' + j.message;
  else { editorRunning = true; renumber(); }
});
document.getElementById('savesteps').addEventListener('click', async () => {
  const j = await postSteps('/test/save');
  document.getElementById('stepsum').textContent = j.ok ? 'Saved: ' + j.file + ' (it is now in the file list too)' : 'Not saved: ' + j.message;
  if (j.ok) { await loadTests(); sel.value = j.file; }
});
document.getElementById('testload').addEventListener('click', async () => {
  if (!sel.value) return;
  const j = await (await fetch('/test/load?file=' + encodeURIComponent(sel.value))).json();
  if (j.ok) { setSteps(j.steps); document.getElementById('testname').value = j.name; }
  else document.getElementById('stepsum').textContent = 'Could not load: ' + j.message;
});
document.getElementById('teststart').addEventListener('click', () => { editorRunning = false; }, true);

function showTest(t) {
  const st = document.getElementById('teststatus'), bar = document.getElementById('testbar');
  if (!t) return;
  const pct = t.total ? Math.min(100, 100 * (t.elapsed || 0) / t.total) : 0;
  bar.style.width = pct + '%';
  [...tbody.querySelectorAll('tr')].forEach((tr, i) =>
    tr.classList.toggle('current', !!(t.running && editorRunning && t.status === 'running' && t.step === i + 1)));
  if (t.running) {
    if (t.status === 'running') {
      st.textContent = `Running ${t.file}: step ${t.step}/${t.steps} (set_speed ${Math.round(t.set_speed)}), ` +
        `${(t.elapsed||0).toFixed(1)} / ${t.total.toFixed(1)} s, saving to ${t.log_name}`;
      slider.value = t.set_speed; tval.textContent = Math.round(t.set_speed);
    } else st.textContent = `${t.file}: ${t.status}…`;
  } else {
    st.textContent = `${t.file}: ${t.status}` + (t.log_name && t.status !== 'waiting for car' ? ` (saved to ${t.log_name})` : '');
  }
}

async function poll() {
  try {
    const s = await (await fetch('/state')).json();
    document.getElementById('log').textContent = s.log_name;
    const age = s.rx_age;
    const dot = document.getElementById('dot');
    if (age === null) { document.getElementById('conn').textContent = 'Waiting for car…'; dot.className = 'dot'; }
    else if (age < 1) { document.getElementById('conn').textContent = 'Car connected'; dot.className = 'dot ok'; }
    else { document.getElementById('conn').textContent = 'No data from car for ' + age.toFixed(1) + ' s'; dot.className = 'dot bad'; }
    if (s.latest) {
      document.getElementById('s_speed').textContent = Math.round(s.latest.speed);
      document.getElementById('s_ct').textContent = Math.round(s.latest.car_target);
      document.getElementById('s_pow').textContent = s.latest.power.toFixed(0);
      document.getElementById('s_dist').textContent = Math.round(s.latest.distance);
      document.getElementById('s_bat').textContent = s.latest.battery.toFixed(2) + ' V';
    }
    draw(s.history);
    showTest(s.test);
  } catch (e) {
    document.getElementById('conn').textContent = 'Lost connection to apj6_live_control.py';
    document.getElementById('dot').className = 'dot bad';
  }
  setTimeout(poll, 200);
}
// ---- tabs
function showTab(name) {
  for (const n of ['live', 'logs']) {
    document.getElementById('tab-' + n).hidden = n !== name;
    document.getElementById('tabbtn-' + n).classList.toggle('on', n === name);
  }
  if (name === 'logs') { if (!logSel.options.length) loadLogList(); drawLogs(); }
}
document.getElementById('tabbtn-live').addEventListener('click', () => showTab('live'));
document.getElementById('tabbtn-logs').addEventListener('click', () => showTab('logs'));

// ---- log viewer
const logSel = document.getElementById('logfile');
const LABELS = {
  set_speed: 'set_speed (sent target)', speed: 'speed (measured)', distance: 'distance (raw sensor)',
  set_distance: 'set_distance (sent gap)', out_a: 'out_a (filtered distance)', out_b: 'out_b (set speed in car)',
  out_c: 'out_c (PID output)', out_d: 'out_d (power)', out_e: 'out_e (battery V)',
  test_time: 'test_time (s)', test_step: 'test_step', millis: 'millis (car clock)', car_id: 'car_id' };
const DEFAULT_PLACE = { set_speed: 1, speed: 1, out_d: 2, out_c: 2 };
const COLORS = ['#7f77dd', '#1d9e75', '#d85a30', '#2f80ed', '#c9a227', '#c0392b', '#8e44ad', '#16a085',
                '#e67e22', '#7f8c8d', '#2c3e50', '#d35400', '#27ae60', '#9b59b6', '#34495e', '#e84393'];
let LOG = null, place = {}, view = null, hoverT = null, drag = null;

function fmtSize(b) { return b > 1e6 ? (b / 1e6).toFixed(1) + ' MB' : Math.max(1, Math.round(b / 1e3)) + ' kB'; }
async function loadLogList() {
  try {
    const files = await (await fetch('/logs')).json();
    const keep = logSel.value;
    logSel.innerHTML = files.length
      ? files.map(f => `<option value="${f.name}">${f.name}  ·  ${new Date(f.mtime * 1000).toLocaleString()}  ·  ${fmtSize(f.size)}</option>`).join('')
      : '<option value="">no logs found</option>';
    if (keep && files.some(f => f.name === keep)) logSel.value = keep;
  } catch (e) { document.getElementById('loginfo').textContent = 'Could not read the log list.'; }
}
document.getElementById('logrefresh').addEventListener('click', loadLogList);
document.getElementById('logopen').addEventListener('click', openLog);
logSel.addEventListener('dblclick', openLog);

async function openLog() {
  const name = logSel.value; if (!name) return;
  const info = document.getElementById('loginfo');
  info.textContent = 'Loading ' + name + '…';
  try {
    const j = await (await fetch('/logs/read?name=' + encodeURIComponent(name))).json();
    if (!j.ok) { info.textContent = 'Could not open: ' + j.message; return; }
    LOG = j;
    const n = j.t.length, dur = n ? j.t[n - 1] : 0;
    info.textContent = `${j.name}: ${n} rows, ${(dur / 60).toFixed(1)} min` +
      (j.restarts.length ? `, ${j.restarts.length} car restart${j.restarts.length > 1 ? 's' : ''}` : ', no car restarts');
    // keep the user's choices for columns that exist, defaults for the rest
    const newPlace = {};
    j.columns.forEach(c => newPlace[c] = (c in place) ? place[c] : (DEFAULT_PLACE[c] || 0));
    place = newPlace;
    buildColumnPicker();
    view = n ? [j.t[0], Math.max(j.t[n - 1], j.t[0] + 1)] : [0, 1];
    hoverT = null;
    drawLogs();
  } catch (e) { info.textContent = 'Could not open ' + name + '.'; }
}

function colColor(c) { return COLORS[LOG.columns.indexOf(c) % COLORS.length]; }
function buildColumnPicker() {
  const box = document.getElementById('logcols');
  box.innerHTML = '';
  LOG.columns.forEach(c => {
    const lab = document.createElement('label');
    lab.innerHTML = `<span class="sw" style="background:${colColor(c)}"></span><span class="nm" title="${LABELS[c] || c}">${LABELS[c] || c}</span>
      <select aria-label="Chart for ${c}"><option value="0">off</option><option value="1">top</option><option value="2">bottom</option></select>`;
    const s = lab.querySelector('select');
    s.value = String(place[c] || 0);
    s.addEventListener('change', () => { place[c] = +s.value; drawLogs(); });
    box.appendChild(lab);
  });
}

// index of the first sample with t >= v (binary search)
function lowerIdx(t, v) { let lo = 0, hi = t.length; while (lo < hi) { const m = (lo + hi) >> 1; if (t[m] < v) lo = m + 1; else hi = m; } return lo; }
function niceStep(range, target) {
  const raw = range / target, p = Math.pow(10, Math.floor(Math.log10(raw))), f = raw / p;
  return (f < 1.5 ? 1 : f < 3.5 ? 2 : f < 7.5 ? 5 : 10) * p;
}
const LM = 52, RM = 10, TM = 8, BM = 22;   // chart margins

function drawPanel(canvas, panel) {
  const c2 = canvas.getContext('2d'), dpr = window.devicePixelRatio || 1;
  const W = canvas.clientWidth, H = canvas.clientHeight;
  if (!W) return;
  canvas.width = W * dpr; canvas.height = H * dpr; c2.setTransform(dpr, 0, 0, dpr, 0, 0);
  c2.clearRect(0, 0, W, H);
  c2.font = '11px system-ui'; c2.lineWidth = 1;
  if (!LOG) { c2.fillStyle = css('--muted'); c2.fillText('No log opened yet.', LM, H / 2); return; }
  const cols = LOG.columns.filter(c => place[c] === panel);
  const t = LOG.t, i0 = Math.max(0, lowerIdx(t, view[0]) - 1), i1 = Math.min(t.length, lowerIdx(t, view[1]) + 1);
  // y range from the visible data
  let lo = Infinity, hi = -Infinity;
  cols.forEach(c => { const d = LOG.data[c]; for (let i = i0; i < i1; i++) { const v = d[i]; if (v !== null) { if (v < lo) lo = v; if (v > hi) hi = v; } } });
  if (!isFinite(lo)) { lo = 0; hi = 1; }
  if (lo > 0 && lo < 0.25 * hi) lo = 0;
  if (hi === lo) { hi += 1; lo -= 1; }
  const pad = (hi - lo) * 0.05; lo -= lo === 0 ? 0 : pad; hi += pad;
  const pw = W - LM - RM, ph = H - TM - BM;
  const x = v => LM + (v - view[0]) / (view[1] - view[0]) * pw;
  const y = v => TM + (1 - (v - lo) / (hi - lo)) * ph;
  // grid
  c2.strokeStyle = css('--line'); c2.fillStyle = css('--muted');
  const ys = niceStep(hi - lo, 5);
  for (let v = Math.ceil(lo / ys) * ys; v <= hi; v += ys) {
    c2.beginPath(); c2.moveTo(LM, y(v)); c2.lineTo(W - RM, y(v)); c2.stroke();
    c2.fillText(+v.toFixed(6), 4, y(v) + 4);
  }
  const xs = niceStep(view[1] - view[0], 8);
  for (let v = Math.ceil(view[0] / xs) * xs; v <= view[1]; v += xs) {
    c2.beginPath(); c2.moveTo(x(v), TM); c2.lineTo(x(v), H - BM); c2.stroke();
    c2.fillText(+v.toFixed(2) + 's', x(v) - 10, H - 6);
  }
  // restarts
  c2.save(); c2.setLineDash([5, 4]); c2.strokeStyle = '#c0392b';
  LOG.restarts.forEach(r => { if (r >= view[0] && r <= view[1]) { c2.beginPath(); c2.moveTo(x(r), TM); c2.lineTo(x(r), H - BM); c2.stroke(); } });
  c2.restore();
  // series (min/max per pixel column when there are many points)
  c2.save(); c2.beginPath(); c2.rect(LM, TM, pw, ph); c2.clip();
  cols.forEach(c => {
    const d = LOG.data[c];
    c2.strokeStyle = colColor(c); c2.lineWidth = 1.4; c2.beginPath();
    let pen = false;
    if (i1 - i0 > 3 * pw) {
      let col = -1, mn = 0, mx = 0;
      const flush = () => { if (col >= 0) { const px = LM + col + 0.5; if (pen) c2.lineTo(px, y(mx)); else c2.moveTo(px, y(mx)); c2.lineTo(px, y(mn)); pen = true; } };
      for (let i = i0; i < i1; i++) {
        const v = d[i]; if (v === null) continue;
        const cc = Math.floor(x(t[i]) - LM);
        if (cc !== col) { flush(); col = cc; mn = mx = v; } else { if (v < mn) mn = v; if (v > mx) mx = v; }
      }
      flush();
    } else {
      for (let i = i0; i < i1; i++) {
        const v = d[i]; if (v === null) { pen = false; continue; }
        if (pen) c2.lineTo(x(t[i]), y(v)); else c2.moveTo(x(t[i]), y(v));
        pen = true;
      }
    }
    c2.stroke();
  });
  // drag selection and hover line
  if (drag && drag.moved) {
    c2.fillStyle = 'rgba(127,119,221,0.15)';
    const a = x(Math.min(drag.t0, drag.t1)), b = x(Math.max(drag.t0, drag.t1));
    c2.fillRect(a, TM, b - a, ph);
  }
  if (hoverT !== null && hoverT >= view[0] && hoverT <= view[1]) {
    c2.strokeStyle = css('--muted'); c2.beginPath(); c2.moveTo(x(hoverT), TM); c2.lineTo(x(hoverT), H - BM); c2.stroke();
  }
  c2.restore();
  if (!cols.length) { c2.fillStyle = css('--muted'); c2.fillText(panel === 1 ? 'Top chart: no columns chosen' : 'Bottom chart: no columns chosen', LM + 8, TM + 16); }
}

function drawLogs() {
  if (document.getElementById('tab-logs').hidden) return;
  drawPanel(document.getElementById('lchart1'), 1);
  drawPanel(document.getElementById('lchart2'), 2);
  const ro = document.getElementById('readout');
  if (!LOG || hoverT === null) { ro.innerHTML = LOG ? 'Move the mouse over a chart to read the values.' : ''; return; }
  let i = lowerIdx(LOG.t, hoverT);
  if (i >= LOG.t.length) i = LOG.t.length - 1;
  if (i > 0 && Math.abs(LOG.t[i - 1] - hoverT) < Math.abs(LOG.t[i] - hoverT)) i--;
  const shown = LOG.columns.filter(c => place[c]);
  ro.innerHTML = `<b>t = ${LOG.t[i].toFixed(2)} s</b> (row ${i + 2})  ` + shown.map(c => {
    const v = LOG.data[c][i];
    return `<span style="color:${colColor(c)}">■</span> ${c} <b>${v === null ? '–' : +v.toFixed(2)}</b>`;
  }).join('   ');
}

function setView(a, b) {
  if (!LOG || !LOG.t.length) return;
  const t0 = LOG.t[0], t1 = Math.max(LOG.t[LOG.t.length - 1], t0 + 1), minSpan = 0.5;
  let span = Math.max(minSpan, Math.min(b - a, t1 - t0));
  a = Math.max(t0, Math.min(a, t1 - span));
  view = [a, a + span];
  drawLogs();
}
function zoom(f, center) {
  if (!view) return;
  const c = center === undefined ? (view[0] + view[1]) / 2 : center;
  setView(c - (c - view[0]) * f, c + (view[1] - c) * f);
}
document.getElementById('zoomin').addEventListener('click', () => zoom(0.5));
document.getElementById('zoomout').addEventListener('click', () => zoom(2));
document.getElementById('zoomreset').addEventListener('click', () => LOG && setView(-Infinity, Infinity));
document.getElementById('panleft').addEventListener('click', () => view && setView(view[0] - (view[1] - view[0]) * 0.4, view[1] - (view[1] - view[0]) * 0.4));
document.getElementById('panright').addEventListener('click', () => view && setView(view[0] + (view[1] - view[0]) * 0.4, view[1] + (view[1] - view[0]) * 0.4));

function tAt(canvas, clientX) {
  const r = canvas.getBoundingClientRect(), pw = r.width - LM - RM;
  const f = Math.max(0, Math.min(1, (clientX - r.left - LM) / pw));
  return view[0] + f * (view[1] - view[0]);
}
document.querySelectorAll('.lcanvas').forEach(cv => {
  cv.addEventListener('pointerdown', e => { if (!LOG) return; cv.setPointerCapture(e.pointerId); const t0 = tAt(cv, e.clientX); drag = {t0, t1: t0, x0: e.clientX, moved: false}; });
  cv.addEventListener('pointermove', e => {
    if (!LOG) return;
    hoverT = tAt(cv, e.clientX);
    if (drag) { drag.t1 = hoverT; drag.moved = drag.moved || Math.abs(e.clientX - drag.x0) > 4; }
    drawLogs();
  });
  cv.addEventListener('pointerup', () => {
    if (drag && drag.moved) setView(Math.min(drag.t0, drag.t1), Math.max(drag.t0, drag.t1));
    drag = null; drawLogs();
  });
  cv.addEventListener('pointerleave', () => { if (!drag) { hoverT = null; drawLogs(); } });
  cv.addEventListener('dblclick', () => LOG && setView(-Infinity, Infinity));
  cv.addEventListener('wheel', e => { if (!LOG) return; e.preventDefault(); zoom(e.deltaY > 0 ? 1.25 : 0.8, tAt(cv, e.clientX)); }, {passive: false});
});
window.addEventListener('resize', drawLogs);

fetch('/set', {method:'POST', headers:{'Content-Type':'application/json'}, body: JSON.stringify({target: 0, initial: true})});
poll();
</script></body></html>
""".replace("__MAX__", str(MAX_TARGET)).replace("__HIST__", str(HISTORY_S))


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass  # keep the console quiet

    def _send(self, code, body, ctype):
        data = body.encode()
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path == "/":
            self._send(200, PAGE, "text/html; charset=utf-8")
        elif self.path == "/tests":
            self._send(200, json.dumps(list_tests()), "application/json")
        elif self.path == "/logs":
            self._send(200, json.dumps(list_logs()), "application/json")
        elif self.path.startswith("/logs/read?name="):
            from urllib.parse import unquote
            name = unquote(self.path.split("=", 1)[1])
            try:
                body = read_log(name)
            except (OSError, ValueError) as err:
                body = {"ok": False, "message": str(err)}
            self._send(200, json.dumps(body, separators=(",", ":")), "application/json")
        elif self.path.startswith("/test/load?file="):
            from urllib.parse import unquote
            path = unquote(self.path.split("=", 1)[1])
            if path not in list_tests():
                self._send(404, json.dumps({"ok": False, "message": "unknown test file"}), "application/json")
                return
            try:
                steps = [{"duration": d, "speed": sp, "distance": dist} for d, sp, dist, _ in read_test(path)]
                body = {"ok": True, "steps": steps, "name": os.path.splitext(os.path.basename(path))[0]}
            except (OSError, ValueError) as err:
                body = {"ok": False, "message": str(err)}
            self._send(200, json.dumps(body), "application/json")
        elif self.path == "/state":
            now = time.time()
            with lock:
                state["last_page"] = now
                body = json.dumps({
                    "target": state["target"],
                    "rx_age": (now - state["last_rx"]) if state["last_rx"] else None,
                    "latest": state["latest"],
                    "history": state["history"],
                    "log_name": state["log_name"],
                    "test": state["test"],
                })
            self._send(200, body, "application/json")
        else:
            self._send(404, "not found", "text/plain")

    def _body(self):
        length = int(self.headers.get("Content-Length", 0))
        return json.loads(self.rfile.read(length) or b"{}")

    def do_POST(self):
        if self.path == "/test/start":
            try:
                path = str(self._body()["file"])
            except (ValueError, KeyError, json.JSONDecodeError):
                self._send(400, "bad request", "text/plain")
                return
            if path not in list_tests():
                self._send(200, json.dumps({"ok": False, "message": "unknown test file"}), "application/json")
                return
            ok, msg = start_test(path)
            self._send(200, json.dumps({"ok": ok, "message": msg}), "application/json")
            return
        if self.path in ("/test/run_steps", "/test/save"):
            try:
                body = self._body()
                steps = steps_from_json(body.get("steps", []))
                name = safe_name(body.get("name", "manual"))
            except (ValueError, json.JSONDecodeError) as err:
                self._send(200, json.dumps({"ok": False, "message": str(err)}), "application/json")
                return
            if self.path == "/test/save":
                path = save_test(name, steps)
                self._send(200, json.dumps({"ok": True, "message": f"saved as {path}", "file": path}), "application/json")
            else:
                ok, msg = start_test(steps=steps, name=name)
                self._send(200, json.dumps({"ok": ok, "message": msg}), "application/json")
            return
        if self.path == "/test/stop":
            if stop_test():
                set_command(0.0)
            self._send(200, "{}", "application/json")
            return
        if self.path != "/set":
            self._send(404, "not found", "text/plain")
            return
        try:
            body = self._body()
            target = float(body["target"])
        except (ValueError, KeyError, json.JSONDecodeError):
            self._send(400, "bad request", "text/plain")
            return
        with lock:
            state["last_page"] = time.time()
            test_running = bool(state["test"] and state["test"].get("running"))
        if body.get("initial") and test_running:
            self._send(200, "{}", "application/json")   # page (re)opened during a test: keep the test going
            return
        if stop_test():
            print("Manual input: test stopped")
        set_command(target)
        with lock:
            state["last_page"] = time.time()
        print(f"Target speed: {state['target']:.0f}")
        self._send(200, "{}", "application/json")


def main():
    ap = argparse.ArgumentParser(description="Live control of the APJ6 car from the browser.")
    ap.add_argument("--test", metavar="CSV", help="start this test case as soon as a car is connected")
    args = ap.parse_args()

    log_name = pick_log_name()
    state["log_name"] = log_name

    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.settimeout(0.5)
    sock.bind(("", UDP_PORT))
    threading.Thread(target=udp_loop, args=(sock, log_name), daemon=True).start()

    server = ThreadingHTTPServer(("127.0.0.1", HTTP_PORT), Handler)
    url = f"http://localhost:{HTTP_PORT}"
    print(f"Listening for the car on UDP port {UDP_PORT}, logging to {log_name}")
    print(f"Open {url} in your browser. Press Ctrl+C to stop.")
    threading.Thread(target=lambda: (time.sleep(0.5), webbrowser.open(url)), daemon=True).start()
    if args.test:
        ok, msg = start_test(args.test)
        print(f"Test {args.test}: {msg}" + ("" if ok else " (not started)"))
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        print("Stopping the car...")
        test_stop.set()
        with lock:
            state["target"] = 0.0
            cars = list(state["cars"])
        for _ in range(5):
            for addr in cars:
                try:
                    sock.sendto(pack_command(0.0), addr)
                except OSError:
                    pass
            time.sleep(0.05)
        server.server_close()
        sock.close()
        close_test_log("stopped")


if __name__ == "__main__":
    main()
