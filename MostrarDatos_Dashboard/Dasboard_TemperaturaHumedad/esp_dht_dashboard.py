import requests
import dash
from dash import dcc, html
from dash.dependencies import Input, Output
from collections import deque
import plotly.graph_objects as go

ESP_URL = "http://192.168.137.243/sensor"  # Cambia IP

# Buffers de datos
max_len = 100
temps = deque(maxlen=max_len)
hums = deque(maxlen=max_len)
sents = deque(maxlen=max_len)
times = deque(maxlen=max_len)

app = dash.Dash(__name__)
app.layout = html.Div([
    html.H2("Monitor DHT11 ESP8266"),
    dcc.Graph(id="live-graph", animate=True),
    dcc.Interval(
        id="interval-component",
        interval=2000,  # cada 2 segundos
        n_intervals=0
    )
])

@app.callback(Output("live-graph", "figure"), Input("interval-component", "n_intervals"))
def update_graph(_):
    try:
        r = requests.get(ESP_URL, timeout=1)
        data = r.json()
        temp = data.get("temperature")
        hum = data.get("humidity")
        sent = data.get("sensacionTermica")
    except Exception:
        temp = hum = sent = None

    from datetime import datetime
    times.append(datetime.now().strftime("%H:%M:%S"))
    temps.append(temp)
    hums.append(hum)
    sents.append(sent)

    fig = go.Figure()
    fig.add_trace(go.Scatter(x=list(times), y=list(temps),
                             mode='lines+markers', name='Temperatura (°C)',
                             line=dict(color='red')))
    fig.add_trace(go.Scatter(x=list(times), y=list(hums),
                             mode='lines+markers', name='Humedad (%)',
                             line=dict(color='blue')))
    fig.add_trace(go.Scatter(x=list(times), y=list(sents),
                             mode='lines+markers', name='Sensacion Termica',
                             line=dict(color='green')))
    fig.update_layout(xaxis_title='Tiempo', yaxis_title='Valor',
                      template='plotly_dark', height=500)
    return fig

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=8050, debug=True)
