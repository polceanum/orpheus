from collections import deque
import time
import random

from nupic.data.inference_shifter import InferenceShifter
from nupic.frameworks.opf.modelfactory import ModelFactory
from nupic.frameworks.opf.clamodel import CLAModel

import imp
modelPath = "/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/model_params.py"
model_params = imp.load_module("model_params",open(modelPath),modelPath,('py','U',imp.PY_SOURCE))

###################################################################################################################

WINDOW = 60

model = None
shifter = None

# Keep the last WINDOW predicted and actual values for plotting.
realHistory = None #deque([0.0] * WINDOW, maxlen=60)
actHistory = None #deque([0.0] * WINDOW, maxlen=60)
predHistory = None #deque([0.0] * WINDOW, maxlen=60)

###################################################################################################################

def initialize():
    global model, shifter, realHistory, actHistory, predHistory
    
    model = ModelFactory.create(model_params.MODEL_PARAMS)
    model.enableInference({'predictedField': 'turn'})
    print "model initialized !"
    
    shifter = InferenceShifter()
    print "shifter initialized !"
    
    realHistory = deque([0.0] * WINDOW, maxlen=60)
    actHistory = deque([0.0] * WINDOW, maxlen=60)
    predHistory = deque([0.0] * WINDOW, maxlen=60)
    

# Get the Game Event usage.
def run(modelInput):
    global model, shifter, realHistory, actHistory, predhistory
    
    modelInput = {}
    
    turn = 0
    
    # Redraw the chart with the new data.
    dist = random.uniform(1,60)
    
    ####################################
    
    # Run the input through the model and shift the resulting prediction.
    modelInput['dist'] = dist
    
    if modelInput['dist'] < 15:
        turn = 1.0
    elif modelInput['dist'] < 25:
        turn = -1.0
    else:
        turn = 0.0
    
    realHistory.append(turn)
    
    modelInput['turn'] = turn
    
    result = model.run(modelInput)
    
    # Update the trailing predicted and actual value deques.
    inference = shifter.shift(result).inferences['multiStepBestPredictions'][0]
    
    if inference is not None:
        actHistory.append(result.rawInput['turn'])
        predHistory.append(inference)
    
    return inference
    

###################################################################################################################

if __name__ == "__main__":
    print "CLATemporal __main__"
    
