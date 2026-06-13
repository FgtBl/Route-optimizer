from pathlib import Path

import folium
import plotly.graph_objects as go
import plotly.express as px
import pandas as pd


class RouteVisualizer:

    def __init__(self):
        pass

    def animate_route(
        self,
        clients,
        route
    ):
        rows = []

        for step, idx in enumerate(route):

            client = clients[idx]

            rows.append(
                {
                    "step": step,
                    "lat": client.lat,
                    "lon": client.lon
                }
            )

        df = pd.DataFrame(rows)

        fig = px.scatter(
            df,
            x="lon",
            y="lat",
            animation_frame="step",
            title="Route Animation"
        )

        fig.show()

    def create_map(
        self,
        clients,
        route,
        output_file="route.html"
    ):
        center_lat = clients[0].lat
        center_lon = clients[0].lon

        fmap = folium.Map(
            location=[center_lat, center_lon],
            zoom_start=12
        )

        folium.Marker(
            location=[center_lat, center_lon],
            popup="Depot",
            icon=folium.Icon(color="red")
        ).add_to(fmap)

        ordered_points = []

        for order, idx in enumerate(route):

            client = clients[idx]

            lat = client.lat
            lon = client.lon

            ordered_points.append(
                [lat, lon]
            )

            popup_text = (
                f"Client {idx}<br>"
                f"Visit order: {order}<br>"
                f"Demand: {client.demand}<br>"
                f"Ready: {client.readyTime}<br>"
                f"Due: {client.dueTime}"
            )

            folium.Marker(
                location=[lat, lon],
                popup=popup_text,
                icon=folium.Icon(color="blue")
            ).add_to(fmap)

        ordered_points.append(
            ordered_points[0]
        )

        folium.PolyLine(
            ordered_points,
            weight=5
        ).add_to(fmap)

        fmap.save(output_file)

        return Path(output_file)

    def create_plot(
        self,
        clients,
        route
    ):
        xs = []
        ys = []

        for idx in route:

            client = clients[idx]

            xs.append(client.lon)
            ys.append(client.lat)

        xs.append(xs[0])
        ys.append(ys[0])

        fig = go.Figure()

        fig.add_trace(
            go.Scatter(
                x=xs,
                y=ys,
                mode="lines+markers",
                text=[
                    f"Stop {i}"
                    for i in range(len(xs))
                ]
            )
        )

        fig.update_layout(
            title="Optimized Route",
            xaxis_title="Longitude",
            yaxis_title="Latitude"
        )

        fig.show()