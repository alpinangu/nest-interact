import interact
from interact.config import InteractConfig

import yaml

with open("config.yaml") as f:
    config_yaml = yaml.safe_load(f)

config_interact = InteractConfig.model_validate(config_yaml)

interact.launch(config_interact)