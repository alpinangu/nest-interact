import nest

appmap = {
    "stoptime": "5.0",
    "timestep": "0.5",
    "buffer": "1",
    "events": "50",
    "errorAt": "-1",
    "from": {
        "binary": "./eventsource.py",
        "np": 2,
    },
    "to": {
        "binary": "./eventlogger.py",
        "np": 2,
    },
}

connmap = {
    "from.out": [
        {
            "receiver": "to.in",
            "width": 10,
        },
    ],
}


nest.SetApplicationMap(appmap)
nest.SetConnectivityMap(connmap)
nest.Launch()
