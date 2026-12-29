import os
import random
import re
from datetime import datetime
import pandas as pd
import streamlit as st

st.set_page_config(
    page_title="TickeEase — University Event & Ticket Management",
    page_icon="🎟️",
    layout="wide",
    initial_sidebar_state="expanded"
)

# ---------------------------------------------------------
# CONSTANTS & FILE PATHS
# ---------------------------------------------------------
DATA_DIR = "data"
OUT_DIR = "output"
os.makedirs(DATA_DIR, exist_ok=True)
os.makedirs(OUT_DIR, exist_ok=True)

EVENTS_FILE = os.path.join(DATA_DIR, "events.txt")
USERS_FILE = os.path.join(DATA_DIR, "users.txt")
SOCIETIES_FILE = os.path.join(DATA_DIR, "societies.txt")
TICKETS_FILE = os.path.join(DATA_DIR, "tickets.txt")

EMAIL_ENDINGS = ["@student.nust.edu.pk", "@seecs.edu.pk"]
CATEGORIES = ["Tech", "Music", "Sports", "Seminar"]

# ---------------------------------------------------------
# HELPER DATA LOADERS & WRITERS
# ---------------------------------------------------------
def load_events():
    if not os.path.exists(EVENTS_FILE):
        return []
    events = []
    with open(EVENTS_FILE, "r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line: continue
            parts = line.split("|")
            if len(parts) == 9:
                events.append({
                    "id": int(parts[0]),
                    "title": parts[1],
                    "society": parts[2],
                    "category": parts[3],
                    "date": parts[4],
                    "venue": parts[5],
                    "price": int(parts[6]),
                    "capacity": int(parts[7]),
                    "sold": int(parts[8])
                })
    # Sort chronologically by date
    events.sort(key=lambda x: x["date"])
    return events

def save_events(events):
    with open(EVENTS_FILE, "w", encoding="utf-8") as f:
        for e in events:
            f.write(f"{e['id']}|{e['title']}|{e['society']}|{e['category']}|{e['date']}|{e['venue']}|{e['price']}|{e['capacity']}|{e['sold']}\n")

def load_students():
    if not os.path.exists(USERS_FILE):
        return []
    students = []
    with open(USERS_FILE, "r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line: continue
            parts = line.split("|")
            if len(parts) == 4:
                students.append({
                    "name": parts[0],
                    "studentId": parts[1],
                    "email": parts[2].lower(),
                    "password": parts[3]
                })
    return students

def save_students(students):
    with open(USERS_FILE, "w", encoding="utf-8") as f:
        for s in students:
            f.write(f"{s['name']}|{s['studentId']}|{s['email']}|{s['password']}\n")

def load_societies():
    if not os.path.exists(SOCIETIES_FILE):
        return []
    societies = []
    with open(SOCIETIES_FILE, "r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line: continue
            parts = line.split("|")
            if len(parts) == 3:
                societies.append({
                    "id": int(parts[0]),
                    "name": parts[1],
                    "password": parts[2]
                })
    return societies

def load_tickets():
    if not os.path.exists(TICKETS_FILE):
        return []
    tickets = []
    with open(TICKETS_FILE, "r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line: continue
            parts = line.split("|")
            if len(parts) == 7:
                tickets.append({
                    "code": parts[0],
                    "eventId": int(parts[1]),
                    "email": parts[2],
                    "name": parts[3],
                    "studentId": parts[4],
                    "qty": int(parts[5]),
                    "checkedIn": parts[6] == "1"
                })
    return tickets

def save_tickets(tickets):
    with open(TICKETS_FILE, "w", encoding="utf-8") as f:
        for t in tickets:
            f.write(f"{t['code']}|{t['eventId']}|{t['email']}|{t['name']}|{t['studentId']}|{t['qty']}|{1 if t['checkedIn'] else 0}\n")

def generate_ticket_code(existing_tickets):
    existing_codes = {t["code"] for t in existing_tickets}
    while True:
        code = f"TE-2026-{random.randint(1000, 9999)}"
        if code not in existing_codes:
            return code

def export_e_ticket_file(ticket, event):
    path = os.path.join(OUT_DIR, f"ticket_{ticket['code']}.txt")
    content = f"""==============================
       TICKEASE E-TICKET
==============================
Ticket code : {ticket['code']}
Event       : {event['title']}
Society     : {event['society']}
Date        : {event['date']}
Venue       : {event['venue']}
Holder      : {ticket['name']} ({ticket['studentId']})
Admits      : {ticket['qty']}
==============================
"""
    with open(path, "w", encoding="utf-8") as f:
        f.write(content)
    return path, content

def total_revenue_recursive(events, society_name, index=None):
    """Recursive revenue calculation matching SocietyPortal C++ logic."""
    if index is None:
        index = len(events)
    if index == 0:
        return 0
    e = events[index - 1]
    rev = (e["price"] * e["sold"]) if e["society"] == society_name else 0
    return rev + total_revenue_recursive(events, society_name, index - 1)

# ---------------------------------------------------------
# SESSION STATE MANAGEMENT
# ---------------------------------------------------------
if "user_type" not in st.session_state:
    st.session_state.user_type = None  # 'student', 'society', or None
if "logged_user" not in st.session_state:
    st.session_state.logged_user = None

# ---------------------------------------------------------
# SIDEBAR NAVIGATION & AUTH STATUS
# ---------------------------------------------------------
st.sidebar.title("🎟️ TickeEase Hub")

if st.session_state.user_type is None:
    st.sidebar.info("Please Log In or Sign Up from the main portal.")
    role_selection = st.sidebar.radio("Select Portal", ["Student Portal", "Society Portal"])
else:
    if st.session_state.user_type == "student":
        st.sidebar.success(f"Logged in as Student:\n**{st.session_state.logged_user['name']}**")
    elif st.session_state.user_type == "society":
        st.sidebar.success(f"Logged in as Society:\n**{st.session_state.logged_user['name']}**")
    
    if st.sidebar.button("🚪 Logout", use_container_width=True):
        st.session_state.user_type = None
        st.session_state.logged_user = None
        st.rerun()

# ---------------------------------------------------------
# STUDENT PORTAL VIEW
# ---------------------------------------------------------
if st.session_state.user_type == "student":
    st.title("🎓 Student Portal")
    tabs = st.tabs(["📅 Browse & Search Events", "🎟️ Book Tickets", "📜 My Tickets & E-Receipts"])

    events = load_events()
    tickets = load_tickets()
    student = st.session_state.logged_user

    # TAB 1: BROWSE EVENTS
    with tabs[0]:
        st.subheader("Explore Upcoming Campus Events")
        c1, c2 = st.columns([1, 2])
        with c1:
            cat_filter = st.selectbox("Filter by Category", ["All Categories"] + CATEGORIES)
        with c2:
            search_query = st.text_input("Search Title or Society", "")

        filtered = events
        if cat_filter != "All Categories":
            filtered = [e for e in filtered if e["category"] == cat_filter]
        if search_query:
            q = search_query.lower()
            filtered = [e for e in filtered if q in e["title"].lower() or q in e["society"].lower()]

        if not filtered:
            st.warning("No events match your criteria.")
        else:
            for e in filtered:
                seats_left = e["capacity"] - e["sold"]
                status_color = "green" if seats_left > 10 else ("orange" if seats_left > 0 else "red")
                
                with st.expander(f"📌 [{e['id']}] {e['title']} — by {e['society']} ({e['category']})", expanded=True):
                    col_a, col_b, col_c = st.columns(3)
                    col_a.markdown(f"**📅 Date:** `{e['date']}`\n\n**📍 Venue:** {e['venue']}")
                    col_b.markdown(f"**💰 Ticket Price:** PKR {e['price']:,}\n\n**🎟️ Seats Sold:** {e['sold']} / {e['capacity']}")
                    col_c.markdown(f"**Status:** :{status_color}[{'SOLD OUT' if seats_left == 0 else f'{seats_left} seats remaining'}]")

    # TAB 2: BOOK TICKETS
    with tabs[1]:
        st.subheader("Reserve Event Tickets")
        available_events = [e for e in events if (e["capacity"] - e["sold"]) > 0]
        
        if not available_events:
            st.error("No upcoming events currently have available seats.")
        else:
            event_options = {f"[{e['id']}] {e['title']} ({e['society']}) - PKR {e['price']}": e for e in available_events}
            selected_label = st.selectbox("Select Event", list(event_options.keys()))
            selected_event = event_options[selected_label]
            
            seats_left = selected_event["capacity"] - selected_event["sold"]
            st.info(f"Available Seats for **{selected_event['title']}**: `{seats_left}`")

            with st.form("booking_form"):
                qty = st.number_input("Select Quantity (1 to 10)", min_value=1, max_value=min(10, seats_left), value=1)
                total_cost = qty * selected_event["price"]
                st.write(f"**Total Cost:** PKR {total_cost:,}")
                submit_booking = st.form_submit_button("🎟️ Confirm & Issue Ticket")

            if submit_booking:
                if len(tickets) >= 2000:
                    st.error("Ticket database is full.")
                else:
                    new_code = generate_ticket_code(tickets)
                    new_ticket = {
                        "code": new_code,
                        "eventId": selected_event["id"],
                        "email": student["email"],
                        "name": student["name"],
                        "studentId": student["studentId"],
                        "qty": qty,
                        "checkedIn": False
                    }
                    tickets.append(new_ticket)
                    
                    # Update event sold count
                    for e in events:
                        if e["id"] == selected_event["id"]:
                            e["sold"] += qty
                            break

                    save_tickets(tickets)
                    save_events(events)
                    
                    path, content = export_e_ticket_file(new_ticket, selected_event)
                    st.balloons()
                    st.success(f"🎉 Booking Successful! Ticket Code: `{new_code}`")
                    st.download_button("📥 Download E-Ticket (.txt)", data=content, file_name=f"ticket_{new_code}.txt", mime="text/plain")

    # TAB 3: MY TICKETS
    with tabs[2]:
        st.subheader("Your Booked Tickets")
        my_tkts = [t for t in tickets if t["email"] == student["email"]]
        
        if not my_tkts:
            st.info("You haven't booked any tickets yet.")
        else:
            events_dict = {e["id"]: e for e in events}
            for t in my_tkts:
                ev = events_dict.get(t["eventId"])
                ev_title = ev["title"] if ev else "(Event Removed)"
                ev_society = ev["society"] if ev else "N/A"
                ev_date = ev["date"] if ev else "N/A"
                ev_venue = ev["venue"] if ev else "N/A"

                with st.container():
                    st.markdown(f"#### 🎫 Ticket `{t['code']}` — {ev_title}")
                    c1, c2, c3 = st.columns(3)
                    c1.write(f"**Society:** {ev_society}\n\n**Date:** {ev_date}")
                    c2.write(f"**Venue:** {ev_venue}\n\n**Quantity:** {t['qty']} Pass(es)")
                    c3.write(f"**Check-in Status:** {'✅ Checked In' if t['checkedIn'] else '⏳ Pending Check-in'}")
                    
                    if ev:
                        _, txt_content = export_e_ticket_file(t, ev)
                        st.download_button("📥 Download Receipt", data=txt_content, file_name=f"ticket_{t['code']}.txt", key=f"dl_{t['code']}")
                    st.markdown("---")

# ---------------------------------------------------------
# SOCIETY PORTAL VIEW
# ---------------------------------------------------------
elif st.session_state.user_type == "society":
    st.title(f"🏛️ Society Dashboard — {st.session_state.logged_user['name']}")
    tabs = st.tabs(["📊 Financial & Sales Dashboard", "➕ Create New Event", "✅ Attendee Check-In", "📥 Export Attendee Roster"])

    events = load_events()
    tickets = load_tickets()
    soc_name = st.session_state.logged_user["name"]
    soc_events = [e for e in events if e["society"] == soc_name]

    # TAB 1: DASHBOARD
    with tabs[0]:
        st.subheader("Society Performance Overview")
        total_rev = total_revenue_recursive(events, soc_name)
        total_sold = sum(e["sold"] for e in soc_events)

        c1, c2, c3 = st.columns(3)
        c1.metric("Total Society Revenue", f"PKR {total_rev:,}")
        c2.metric("Total Tickets Sold", total_sold)
        c3.metric("Active Events Managed", len(soc_events))

        st.markdown("### Event Sales Progress")
        if not soc_events:
            st.info("No active events found for your society.")
        else:
            for e in soc_events:
                pct = float(e["sold"]) / float(e["capacity"]) if e["capacity"] > 0 else 0.0
                st.write(f"**{e['title']}** ({e['date']}) — Sold: {e['sold']}/{e['capacity']} seats (PKR {e['price'] * e['sold']:,})")
                st.progress(pct)

    # TAB 2: CREATE EVENT
    with tabs[1]:
        st.subheader("Schedule a New Campus Event")
        with st.form("create_event_form"):
            title = st.text_input("Event Title")
            category = st.selectbox("Category", CATEGORIES)
            date_str = st.text_input("Date & Time (Format: YYYY-MM-DD HH:MM)", value="2026-05-15 18:00")
            venue = st.text_input("Venue / Location")
            price = st.number_input("Ticket Price (PKR)", min_value=0, value=0, step=50)
            capacity = st.number_input("Total Seat Capacity", min_value=1, value=100, step=10)

            submit_event = st.form_submit_button("🚀 Publish Event")

        if submit_event:
            # Validation
            if not title or not venue or not date_str:
                st.error("All fields are required.")
            elif "|" in title or "|" in venue or "|" in date_str:
                st.error("The pipe '|' character is forbidden.")
            elif not re.match(r"^\d{4}-\d{2}-\d{2} \d{2}:\d{2}$", date_str):
                st.error("Invalid date format! Must be exactly YYYY-MM-DD HH:MM.")
            elif len(events) >= 200:
                st.error("Maximum event storage limit reached (200).")
            else:
                next_id = max([e["id"] for e in events], default=0) + 1
                new_e = {
                    "id": next_id,
                    "title": title,
                    "society": soc_name,
                    "category": category,
                    "date": date_str,
                    "venue": venue,
                    "price": price,
                    "capacity": capacity,
                    "sold": 0
                }
                events.append(new_e)
                events.sort(key=lambda x: x["date"])  # Insertion sort equivalent
                save_events(events)
                st.success(f"🎉 Event '{title}' published successfully with ID: {next_id}!")
                st.rerun()

    # TAB 3: CHECK-IN ATTENDEES
    with tabs[2]:
        st.subheader("Event Venue Ticket Check-In")
        code_input = st.text_input("Enter or Scan Ticket Code (e.g. TE-2026-1042)").upper().strip()
        
        if st.button("Verify Ticket"):
            if not code_input:
                st.warning("Please enter a ticket code.")
            else:
                t_match = next((t for t in tickets if t["code"] == code_input), None)
                if not t_match:
                    st.error("❌ Ticket Code Not Found in Database!")
                else:
                    e_match = next((e for e in events if e["id"] == t_match["eventId"]), None)
                    if not e_match or e_match["society"] != soc_name:
                        st.error("⚠️ This ticket belongs to an event managed by a different society!")
                    elif t_match["checkedIn"]:
                        st.warning(f"⚠️ Ticket `{code_input}` has ALREADY been checked in for {t_match['name']}!")
                    else:
                        t_match["checkedIn"] = True
                        save_tickets(tickets)
                        st.success(f"✅ Check-In Successful! Holder: **{t_match['name']}** ({t_match['studentId']}) | Admits: {t_match['qty']}")

    # TAB 4: EXPORT ATTENDEE ROSTER
    with tabs[3]:
        st.subheader("Export Event Attendee Roster")
        if not soc_events:
            st.info("No events to export.")
        else:
            ev_sel = st.selectbox("Select Event to Export", soc_events, format_func=lambda x: f"[{x['id']}] {x['title']}")
            ev_tickets = [t for t in tickets if t["eventId"] == ev_sel["id"]]

            if not ev_tickets:
                st.warning("No tickets registered for this event yet.")
            else:
                df = pd.DataFrame(ev_tickets)
                df["Status"] = df["checkedIn"].apply(lambda x: "Checked In" if x else "Not Checked In")
                df_export = df[["code", "name", "studentId", "email", "qty", "Status"]].rename(columns={
                    "code": "Ticket Code",
                    "name": "Full Name",
                    "studentId": "Student ID",
                    "email": "Email Address",
                    "qty": "Admit Qty"
                })
                
                st.dataframe(df_export, use_container_width=True)
                csv_data = df_export.to_csv(index=False)
                st.download_button(
                    "📥 Download CSV Roster",
                    data=csv_data,
                    file_name=f"attendees_event_{ev_sel['id']}.csv",
                    mime="text/csv"
                )

# ---------------------------------------------------------
# AUTHENTICATION SCREEN (IF NOT LOGGED IN)
# ---------------------------------------------------------
else:
    events = load_events()
    students = load_students()
    societies = load_societies()

    if role_selection == "Student Portal":
        st.title("🎓 Student Portal Authentication")
        tab_login, tab_signup = st.tabs(["🔑 Log In", "📝 Sign Up"])

        with tab_login:
            with st.form("student_login_form"):
                email = st.text_input("NUST Student Email").lower().strip()
                password = st.text_input("Password", type="password")
                btn_login = st.form_submit_button("Log In")

            if btn_login:
                match = next((s for s in students if s["email"] == email and s["password"] == password), None)
                if match:
                    st.session_state.user_type = "student"
                    st.session_state.logged_user = match
                    st.success("Login successful!")
                    st.rerun()
                else:
                    st.error("Invalid email or password.")

        with tab_signup:
            with st.form("student_signup_form"):
                name = st.text_input("Full Name")
                student_id = st.text_input("Student ID (e.g. 364910)")
                email = st.text_input("NUST Student Email (e.g. user@student.nust.edu.pk)").lower().strip()
                password = st.text_input("Password (min 6 characters)", type="password")
                btn_signup = st.form_submit_button("Create Account")

            if btn_signup:
                if not name or not student_id or not email or not password:
                    st.error("All fields are required.")
                elif "|" in name or "|" in student_id or "|" in email or "|" in password:
                    st.error("The pipe '|' character is not allowed.")
                elif not any(email.endswith(domain) for domain in EMAIL_ENDINGS):
                    st.error("Must use a valid NUST email (@student.nust.edu.pk or @seecs.edu.pk).")
                elif len(password) < 6:
                    st.error("Password must be at least 6 characters long.")
                elif any(s["email"] == email for s in students):
                    st.error("An account with this email already exists.")
                elif len(students) >= 500:
                    st.error("Student registration capacity reached.")
                else:
                    new_s = {"name": name, "studentId": student_id, "email": email, "password": password}
                    students.append(new_s)
                    save_students(students)
                    st.success("Account created successfully! You can now log in.")

    elif role_selection == "Society Portal":
        st.title("🏛️ Society Portal Authentication")
        with st.form("society_login_form"):
            soc_names = [s["name"] for s in societies]
            selected_soc = st.selectbox("Select Society", soc_names if soc_names else ["No societies loaded"])
            password = st.text_input("Society Password", type="password")
            btn_soc_login = st.form_submit_button("Society Login")

        if btn_soc_login:
            match = next((s for s in societies if s["name"] == selected_soc and s["password"] == password), None)
            if match:
                st.session_state.user_type = "society"
                st.session_state.logged_user = match
                st.success(f"Logged in as {match['name']}!")
                st.rerun()
            else:
                st.error("Incorrect password for selected society.")
