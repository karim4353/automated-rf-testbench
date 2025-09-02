import pandas as pd
from sklearn.linear_model import LinearRegression
import joblib
import os

def train_model(csv_path='results/logs/rssi_vs_attenuation_log.csv'):
    df = pd.read_csv(csv_path)
    X = df[['tx_power', 'attenuation']].fillna(0)
    y = df['rssi']
    model = LinearRegression()
    model.fit(X, y)
    joblib.dump(model, 'stretch/ml_predictor/model.pkl')
    print("Model trained and saved to stretch/ml_predictor/model.pkl")

def predict_optimal_tx_power(attenuation, target_rssi=-80):
    model = joblib.load('stretch/ml_predictor/model.pkl')
    tx_power = (target_rssi - model.intercept_) / model.coef_[0] - model.coef_[1] * attenuation / model.coef_[0]
    return max(10, min(16, round(tx_power)))

if __name__ == "__main__":
    os.makedirs('stretch/ml_predictor', exist_ok=True)
    train_model()
    optimal_power = predict_optimal_tx_power(attenuation=20)
    print(f"Optimal TX power for attenuation=20 dB: {optimal_power} dBm")