# =========================================================
# AI TRADE JOURNAL
# =========================================================

# =========================================================
# IMPORTS
# =========================================================

import streamlit as st
import pandas as pd
import os
import requests

# =========================================================
# PAGE CONFIG
# =========================================================

st.set_page_config(
    page_title="AI TRADE JOURNAL",
    layout="wide"
)

# =========================================================
# BACKGROUND
# =========================================================

st.markdown("""
<style>

.stApp {
    background-color: #0e1117;
    color: white;
}

</style>
""", unsafe_allow_html=True)

# =========================================================
# TELEGRAM
# =========================================================

TOKEN = "YOUR_BOT_TOKEN"

CHAT_ID = "YOUR_CHAT_ID"

def send_telegram(message):

    url = f"https://api.telegram.org/bot{TOKEN}/sendMessage"

    data = {
        "chat_id": CHAT_ID,
        "text": message
    }

    requests.post(url, data=data)

# =========================================================
# TITLE
# =========================================================

st.title("AI TRADE JOURNAL")

st.success("UPLOAD YOUR TRADE")

# =========================================================
# SCREENSHOT UPLOAD
# =========================================================

uploaded_file = st.file_uploader(
    "UPLOAD SCREENSHOT",
    type=["png", "jpg", "jpeg"]
)

if uploaded_file is not None:

    with open(uploaded_file.name, "wb") as f:

        f.write(uploaded_file.getbuffer())

    st.success("SCREENSHOT UPLOADED")

# =========================================================
# JOURNAL FORM
# =========================================================

pair = st.selectbox(
    "PAIR",
    [
        "BTCUSDT",
        "ETHUSDT",
        "XRPUSDT",
        "XAUUSD"
    ]
)

session = st.selectbox(
    "SESSION",
    [
        "LONDON",
        "NEW YORK",
        "ASIAN"
    ]
)

bias = st.selectbox(
    "BIAS",
    [
        "BULLISH",
        "BEARISH"
    ]
)

setup = st.selectbox(
    "SETUP",
    [
        "MSS + FVG",
        "OB TAP",
        "LIQUIDITY SWEEP",
        "MICRO MSS"
    ]
)

emotion = st.selectbox(
    "EMOTION",
    [
        "CALM",
        "FOMO",
        "REVENGE",
        "CONFIDENT"
    ]
)

result = st.selectbox(
    "RESULT",
    [
        "WIN",
        "LOSS",
        "BREAKEVEN"
    ]
)

confidence = st.slider(
    "CONFIDENCE %",
    0,
    100,
    70
)

notes = st.text_area(
    "AI NOTES"
)

# =========================================================
# SAVE BUTTON
# =========================================================

if st.button("SAVE JOURNAL"):

    journal_file = "journal.csv"

    if not os.path.exists(journal_file):

        journal_df = pd.DataFrame(columns=[
            "PAIR",
            "SESSION",
            "BIAS",
            "SETUP",
            "EMOTION",
            "RESULT",
            "CONFIDENCE",
            "NOTES"
        ])

        journal_df.to_csv(
            journal_file,
            index=False
        )

    new_data = pd.DataFrame([{
        "PAIR": pair,
        "SESSION": session,
        "BIAS": bias,
        "SETUP": setup,
        "EMOTION": emotion,
        "RESULT": result,
        "CONFIDENCE": confidence,
        "NOTES": notes
    }])

    history = pd.read_csv(journal_file)

    history = pd.concat(
        [history, new_data],
        ignore_index=True
    )

    history.to_csv(
        journal_file,
        index=False
    )

    send_telegram(
        f"""
NEW TRADE JOURNAL SAVED

PAIR: {pair}

SESSION: {session}

RESULT: {result}

CONFIDENCE: {confidence}%
"""
    )

    st.success("JOURNAL SAVED")

# =========================================================
# HISTORY
# =========================================================

st.markdown("## JOURNAL HISTORY")

if os.path.exists("journal.csv"):

    history = pd.read_csv("journal.csv")

    st.dataframe(history)

# =========================================================
# STATS
# =========================================================

st.markdown("## AI STATS")

if os.path.exists("journal.csv"):

    history = pd.read_csv("journal.csv")

    wins = len(
        history[history["RESULT"] == "WIN"]
    )

    losses = len(
        history[history["RESULT"] == "LOSS"]
    )

    total = wins + losses

    if total > 0:

        winrate = round(
            (wins / total) * 100,
            2
        )

    else:

        winrate = 0

    st.metric(
        "WIN RATE",
        f"{winrate}%"
    )

    st.metric(
        "TOTAL TRADES",
        len(history)
    )

# =========================================================
# FOOTER
# =========================================================

st.markdown("---")

st.caption("AI TRADE JOURNAL")