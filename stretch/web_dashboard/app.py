from flask import Flask, render_template
import os
import pandas as pd
import glob

app = Flask(__name__)

@app.route('/')
def dashboard():
    log_files = glob.glob('results/logs/*.csv')
    plots = glob.glob('results/plots/*.png')
    data = []
    for log in log_files:
        df = pd.read_csv(log)
        test_name = os.path.basename(log).replace('_log.csv', '')
        data.append({'test_name': test_name, 'data': df.to_dict(orient='records')})
    return render_template('index.html', data=data, plots=plots)

if __name__ == '__main__':
    app.run(debug=True)