from collections import deque
import time
import random
import os.path
import pickle

from nupic.data.inference_shifter import InferenceShifter
from nupic.frameworks.opf.modelfactory import ModelFactory
from nupic.frameworks.opf.clamodel import CLAModel

import imp
modelPath = "/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/model_params.py"
model_params = imp.load_module("model_params",open(modelPath),modelPath,('py','U',imp.PY_SOURCE))

###################################################################################################################

def updatePredictionSequence(seq,pred,stepDiff):
    imgs = deque([0.0] * 60, maxlen=10)
    
    if len(seq) == 0:
        return pred
    
    #print seq
    #print pred
    
    for i in range(stepDiff, len(seq)):
        #print "a: " + str(i) + " " + str(seq[i])
        imgs.append(seq[i])
    for i in range((len(pred)-stepDiff), len(pred)):
        #print "b: " + str(i) + " " + str(pred[i])
        imgs.append(pred[i])
    
    for i in range(1,len(pred)):
        imgs[i] = imgs[i]*0.8 + pred[i]*0.2
        
    return imgs

###################################################################################################################

model = None
shifter = None

imagBuffer = deque([0.0] * 60, maxlen=60)
lastImag = None
learningEnabled = True

###################################################################################################################

def initialize():
    global model, shifter
    
    model = ModelFactory.create(model_params.MODEL_PARAMS)
    model.enableInference({'predictedField': 'result'})
    #print "model initialized !"
    
    shifter = InferenceShifter()
    #print "shifter initialized !"
    
#---------------------------------------#

def enableLearning():
    global model, learningEnabled
    model.enableLearning()
    learningEnabled = True

def disableLearning():
    global model, learningEnabled
    model.disableLearning()
    learningEnabled = False

#---------------------------------------#

def saveToFile(loc):
    global model, imagBuffer
    if not os.path.isfile("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/temp/"+str(loc)):
        model.save("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/temp/"+str(loc))
        with open("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/temp/"+str(loc)+"/imagBuffer.pkl", 'wb') as f:
            pickle.dump(imagBuffer, f, pickle.HIGHEST_PROTOCOL)
        open("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/temp/"+str(loc)+"/done", 'a').close()
    #print 'model saved !'

def loadFromFile(loc):
    global model, shifter, imagBuffer, lastImag
    
    while not os.path.isfile("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/temp/"+str(loc)+"/done"):
        time.sleep(0.01)
    
    model = CLAModel.load("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/temp/"+str(loc))
    with open("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/temp/"+str(loc)+"/imagBuffer.pkl", 'r') as f:
        imagBuffer = pickle.load(f)
        lastImag = imagBuffer[0]
    #print "model loaded !"
    
    shifter = InferenceShifter()
    #print "shifter initialized !"

#---------------------------------------#

# Get the Game Event usage.
def run(modelInput):
    global model, shifter, imagBuffer, lastImag
    '''
    if not learningEnabled:
        modelInput['result'] = lastImag
        #print '>>',lastImag,'<<'
    '''
    result = model.run(modelInput)
    
    # Update the trailing predicted and actual value deques.
    #inference = shifter.shift(result).inferences['multiStepBestPredictions'][1]
    
    #if inference is None:
    #    inference = 0.0
    '''
    imags = deque([0.0] * 60, maxlen=10)
    for i in range(1,11):
        inference = result.inferences['multiStepBestPredictions'][i]
        
        if inference is not None:
            imags.append(inference)
        
    imagBuffer = updatePredictionSequence(imagBuffer, imags, 1)
    lastImag = imagBuffer[0]
    '''
    rvalue = 0.0
    inference = shifter.shift(result).inferences['multiStepBestPredictions'][5]
    if inference is not None:
        rvalue = inference
    
    return rvalue
    

###################################################################################################################

if __name__ == "__main__":
    print "CLATemporal __main__"
    
