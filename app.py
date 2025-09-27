from flask import Flask, render_template, request, redirect, url_for, session, flash
import subprocess
import os

app = Flask(__name__)
app.secret_key = "supersecretkey"

CPLUS_EXEC = os.path.join(os.getcwd(), "hotel_management.exe")  # Use "hotel_management" on Linux/Mac
MANAGER_PASSWORD = "admin123"

def run_command(args):
    try:
        result = subprocess.run([CPLUS_EXEC] + args, capture_output=True, text=True, check=True)
        return result.stdout.strip()
    except FileNotFoundError:
        return "Error: C++ executable not found."
    except subprocess.CalledProcessError as e:
        return f"Error: {e}"

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/customer', methods=['GET', 'POST'])
def customer():
    inventory = run_command(["status"]).split('\n')
    bill = ""
    if request.method == 'POST':
        customer_name = request.form['name'].strip()
        age = request.form['age'].strip()
        days = request.form['days'].strip()

        if not customer_name or not age.isdigit() or not days.isdigit():
            flash("Please enter valid name, age, and days!")
            return render_template('customer.html', inventory=inventory, bill=bill)

        orders = []
        for item in ["rooms", "pasta", "burger", "noodles", "shake", "chicken"]:
            qty = request.form.get(item, "").strip()
            if qty.isdigit() and int(qty) > 0:
                orders.append(f"{item}:{qty}")

        if not orders:
            flash("Please select at least one item to order!")
            return render_template('customer.html', inventory=inventory, bill=bill)

        cmd_args = ["order", customer_name, days] + orders
        bill = run_command(cmd_args)
        flash("Order confirmed!")

        inventory = run_command(["status"]).split('\n')

    return render_template('customer.html', inventory=inventory, bill=bill)

@app.route('/manager', methods=['GET', 'POST'])
def manager():
    if 'logged_in' not in session:
        return redirect(url_for('login'))

    if request.method == 'POST':
        if request.form.get("reset"):
            output = run_command(["reset"])
            flash(output)

    inventory = run_command(["status"]).split('\n')

    # Calculate total revenue
    total_revenue = 0
    for line in inventory:
        parts = line.split()
        if len(parts) == 4:
            price = int(parts[1].split(":")[1])
            sold = int(parts[3].split(":")[1])
            total_revenue += sold * price

    return render_template('manager.html', inventory=inventory, total_revenue=total_revenue)

@app.route('/login', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        password = request.form['password']
        if password == MANAGER_PASSWORD:
            session['logged_in'] = True
            return redirect(url_for('manager'))
        else:
            flash("Incorrect password!")
    return render_template('login.html')

@app.route('/logout')
def logout():
    session.pop('logged_in', None)
    return redirect(url_for('index'))

if __name__ == "__main__":
    app.run(debug=True)
